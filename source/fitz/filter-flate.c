// Copyright (C) 2004-2021 Artifex Software, Inc.
//
// This file is part of MuPDF.
//
// MuPDF is free software: you can redistribute it and/or modify it under the
// terms of the GNU Affero General Public License as published by the Free
// Software Foundation, either version 3 of the License, or (at your option)
// any later version.
//
// MuPDF is distributed in the hope that it will be useful, but WITHOUT ANY
// WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
// FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License for more
// details.
//
// You should have received a copy of the GNU Affero General Public License
// along with MuPDF. If not, see <https://www.gnu.org/licenses/agpl-3.0.en.html>
//
// Alternative licensing terms are available from the licensor.
// For commercial licensing, see <https://www.artifex.com/> or contact
// Artifex Software, Inc., 39 Mesa Street, Suite 108A, San Francisco,
// CA 94129, USA, for further information.

#include "mupdf/fitz.h"

#include <zlib.h>

#include <string.h>

typedef struct
{
    // 原文件流
	fz_stream *chain;
    // zlib库中的流对象
	z_stream z;
    // 解压结果缓存
	unsigned char buffer[4096];
} fz_inflate_state;

void *fz_zlib_alloc(void *ctx, unsigned int items, unsigned int size)
{
	return Memento_label(fz_malloc_no_throw(ctx, (size_t)items * size), "zlib_alloc");
}

void fz_zlib_free(void *ctx, void *ptr)
{
	fz_free(ctx, ptr);
}

/**
 * FlateDecode 解压缩
 * @param ctx
 * @param stm
 * @param required 指定需要读取字节数
 * @return
 */
static int
next_flated(fz_context *ctx, fz_stream *stm, size_t required)
{
	fz_inflate_state *state = stm->state;
	fz_stream *chain = state->chain;
	z_streamp zp = &state->z;
	int code;
	unsigned char *outbuf = state->buffer;
	int outlen = sizeof(state->buffer);

	if (stm->eof)
		return EOF;

    //zp.next_in = 待解压数据
    //zp.next_out = 解压以后数据存储的 buffer
    //zp.avail_in = 待解压数据的长度
    //zp.avail_out = 解压数据存储 buffer 的长度.
	zp->next_out = outbuf;
	zp->avail_out = outlen;

	while (zp->avail_out > 0)
	{
		// 还有多少可读字节
        zp->avail_in = (uInt)fz_available(ctx, chain, 1);
		zp->next_in = chain->rp;

        // zlib解压
        // flsuh参数：
        //  Z_NO_FLUSH：通常设置为该值，允许压缩算法决定累积多少数据再产生输出，以达到压缩效率最高。
        //  Z_SYNC_FLUSH：将所有等待输出的数据刷新到输出缓冲区，以字节为边界进行对齐。该刷新可能会降低压缩算法的压缩效率，它只用于必要的时候。
        //  Z_FINISH：如果输入和待输出的数据都被处理完，则返回 Z_STREAM_END。如果返 回 Z_OK or Z_BUF_ERROR 则需要再次调用 Z_FINISH 直到返回 Z_STREAM_END
		code = inflate(zp, Z_SYNC_FLUSH);

        //__android_log_print(ANDROID_LOG_ERROR, "xzc", "next_flated,avail_out = %d",zp->avail_out);

        //__android_log_print(ANDROID_LOG_ERROR, "xzc", "next_flated,code = %d",code);

		chain->rp = chain->wp - zp->avail_in;

		if (code == Z_STREAM_END)
		{
			break;
		}
		else if (code == Z_BUF_ERROR)
		{
			fz_warn(ctx, "premature end of data in flate filter");
			break;
		}
		else if (code == Z_DATA_ERROR && zp->avail_in == 0)
		{
			fz_warn(ctx, "ignoring zlib error: %s", zp->msg);
			break;
		}
		else if (code == Z_DATA_ERROR && !strcmp(zp->msg, "incorrect data check"))
		{
			fz_warn(ctx, "ignoring zlib error: %s", zp->msg);
			chain->rp = chain->wp;
			break;
		}
		else if (code != Z_OK)
		{
			fz_throw(ctx, FZ_ERROR_LIBRARY, "zlib error: %s", zp->msg);
		}
	}

    // 解压结果
	stm->rp = state->buffer;
	stm->wp = state->buffer + outlen - zp->avail_out;
	stm->pos += outlen - zp->avail_out;
	if (stm->rp == stm->wp)
	{
		stm->eof = 1;
		return EOF;
	}
	return *stm->rp++;
}

static void
close_flated(fz_context *ctx, void *state_)
{
	fz_inflate_state *state = (fz_inflate_state *)state_;
	int code;

	code = inflateEnd(&state->z);
	if (code != Z_OK)
		fz_warn(ctx, "zlib error: inflateEnd: %s", state->z.msg);

	fz_drop_stream(ctx, state->chain);
	fz_free(ctx, state);
}

static void seek_flated(fz_context *ctx, fz_stream *stm, int64_t offset, int whence)
{
    fz_inflate_state *state = stm->state;
    fz_stream *chain = state->chain;
    // 没有实现seek,通过读的方式seek
    if(chain->seek == NULL)
    {
        fz_seek(ctx, chain, offset, whence);
        return;
    }
    chain->seek(ctx,chain,offset,whence);

    stm->rp = state->buffer;
    stm->wp = state->buffer;
    stm->pos = 0;
}

fz_stream *
fz_open_flated(fz_context *ctx, fz_stream *chain, int window_bits)
{
	fz_inflate_state *state;
	int code;

	state = fz_malloc_struct(ctx, fz_inflate_state);
	state->z.zalloc = fz_zlib_alloc;
	state->z.zfree = fz_zlib_free;
	state->z.opaque = ctx;
	state->z.next_in = NULL;
	state->z.avail_in = 0;

    // zlib初始化,返回z_stream
	code = inflateInit2(&state->z, window_bits);
	if (code != Z_OK)
	{
		fz_free(ctx, state);
		fz_throw(ctx, FZ_ERROR_LIBRARY, "zlib error: inflateInit2 failed");
	}

    // 原文件流 源流
	state->chain = fz_keep_stream(ctx, chain);

    // 创建 zlib解压流
    fz_stream *stm = fz_new_stream(ctx, state, next_flated, close_flated);
    // 层次包装,实现seek函数,得一层层实现
    // pdf_document(文件流) -> endstream_filter(未加密读取流)/crypt_stm(加密解码流) -> build_filter(图片解码/对象流解码流) -> null_filter(经过解密、解码...后的原始数据读取流)
    //stm->seek = seek_flated;
	return stm;
}
