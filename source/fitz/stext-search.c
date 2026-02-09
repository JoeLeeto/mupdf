// Copyright (C) 2004-2024 Artifex Software, Inc.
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

#include <string.h>
#include <limits.h>
#include <assert.h>

/* Enumerate marked selection */

static float hdist(fz_point *dir, fz_point *a, fz_point *b)
{
	float dx = b->x - a->x;
	float dy = b->y - a->y;
	return fz_abs(dx * dir->x - dy * dir->y);
}

static float vdist(fz_point *dir, fz_point *a, fz_point *b)
{
	float dx = b->x - a->x;
	float dy = b->y - a->y;
	return fz_abs(dx * dir->y - dy * dir->x);
}

static float vecdot(fz_point a, fz_point b)
{
	return a.x * b.x + a.y * b.y;
}

static float linedist(fz_point origin, fz_point dir, fz_point q)
{
	return vecdot(dir, fz_make_point(q.x - origin.x, q.y - origin.y));
}

static int line_length(fz_stext_line *line)
{
	fz_stext_char *ch;
	int n = 0;
	for (ch = line->first_char; ch; ch = ch->next)
		++n;
	return n;
}

static float largest_size_in_line(fz_stext_line *line)
{
	fz_stext_char *ch;
	float size = 0;
	for (ch = line->first_char; ch; ch = ch->next)
		if (ch->size > size)
			size = ch->size;
	return size;
}

/**
 * 在行中查找触摸的字符
 * @param line
 * @param idx 行中字符数
 * @param q 触摸点
 * @return
 */
static int find_closest_in_line(fz_stext_line *line, int idx, fz_point q)
{
	fz_stext_char *ch;
	float closest_dist = 1e30f;
    // 初始化,选中行中最后一个字符
	int closest_idx = idx;
	float d1, d2;

    // 一半行高
	float hsize = largest_size_in_line(line) / 2;
    // 垂直方向
	fz_point vdir = fz_make_point(-line->dir.y, line->dir.x);
    // 行方向
	fz_point hdir = line->dir;

	// Compute mid-line from quads!
    // 行的中线
	fz_point p1 = fz_make_point(
		(line->first_char->quad.ll.x + line->first_char->quad.ul.x) / 2,
		(line->first_char->quad.ll.y + line->first_char->quad.ul.y) / 2
	);

	// Signed distance perpendicular mid-line (positive is below)
    // 触摸点在行外的情况
	float vdist = linedist(p1, vdir, q);
	if (vdist < -hsize)
		return idx;
	if (vdist > hsize)
        // 在行的下方
		return idx + line_length(line);

    // 触摸点在行内的情况
	for (ch = line->first_char; ch; ch = ch->next)
	{
		if (ch->bidi & 1)
		{
			d1 = fz_abs(linedist(ch->quad.lr, hdir, q));
			d2 = fz_abs(linedist(ch->quad.ll, hdir, q));
		}
		else
		{
            // bidi为0：从左往右
            // 计算触摸点,与 字符 左下角、右下角的水平距离,q - ch
			d1 = fz_abs(linedist(ch->quad.ll, hdir, q));
			d2 = fz_abs(linedist(ch->quad.lr, hdir, q));
		}
		if (d1 < closest_dist)
		{
			closest_dist = d1;
			closest_idx = idx;
		}

		if (d2 < closest_dist)
		{
			closest_dist = d2;
			closest_idx = idx + 1;
		}

        // 累加字符数
		++idx;
	}

	return closest_idx;
}

static int find_closest_in_page(fz_stext_page *page, fz_point q)
{
	fz_stext_block *block;
	fz_stext_line *line;
	fz_stext_line *closest_line = NULL;
    // 整页的第几个字符
	int closest_idx = 0;
    // 初始化距离无限大
	float closest_vdist = 1e30f;
	float closest_hdist = 1e30f;
    // 累加字符数
	int idx = 0;

    // 遍历块
	for (block = page->first_block; block; block = block->next)
	{
        // 非文本,跳过
		if (block->type != FZ_STEXT_BLOCK_TEXT)
			continue;
        // 遍历文本块中的行
		for (line = block->u.t.first_line; line; line = line->next)
		{
            // 根据各个字符大小,统计行的高度,即最大字符的字符大小 / 2
			float hsize = largest_size_in_line(line) / 2;
            // 行的方向
			fz_point hdir = line->dir;
            //__android_log_print(ANDROID_LOG_ERROR, "xzc", "find_closest_in_page,hdir(%f,%f)",hdir.x,hdir.y);
            // 构建行的垂直方向
            // 水平(1,0) -> (0,1)
            // 垂直(0,1) -> (-1,0)
			fz_point vdir = fz_make_point(-line->dir.y, line->dir.x);

			// Compute mid-line from quads!
            // 计算 行 中线 的两个端点
			fz_point p1 = fz_make_point(
				(line->first_char->quad.ll.x + line->first_char->quad.ul.x) / 2,
				(line->first_char->quad.ll.y + line->first_char->quad.ul.y) / 2
			);
			fz_point p2 = fz_make_point(
				(line->last_char->quad.lr.x + line->last_char->quad.ur.x) / 2,
				(line->last_char->quad.lr.y + line->last_char->quad.ur.y) / 2
			);
            //__android_log_print(ANDROID_LOG_ERROR, "xzc", "find_closest_in_page,q(%f,%f)",q.x,q.y);
            //__android_log_print(ANDROID_LOG_ERROR, "xzc", "find_closest_in_page,p1(%f,%f)",p1.x,p1.y);
            //__android_log_print(ANDROID_LOG_ERROR, "xzc", "find_closest_in_page,p2(%f,%f)",p2.x,p2.y);

			// Signed distance perpendicular mid-line (positive is below) (pdf文档,左上为原点)
            // 垂直中线的距离（正数表示 触摸点在中线下方,即 q - p1）
            // 两点间的垂直距离   vdir:(-1,0),即 文字竖排版,保留的就是x上的距离
			float vdist = linedist(p1, vdir, q);

			// Signed distance tangent to mid-line from end points (positive is to end)
            // 从端点到中线切线的距离（正数表示到终点）
            // 触摸点 与 中线端点 的水平距离,hdir: (0,1)
			float hdist1 = linedist(p1, hdir, q);
			float hdist2 = linedist(p2, hdir, q);

			// Within the line itself!
            // 在行内
			if (vdist >= -hsize && vdist <= hsize && (hdist1 > 0) != (hdist2 > 0))
			{
                //__android_log_print(ANDROID_LOG_ERROR, "xzc", "find_closest_in_page,get");
				closest_vdist = 0;
				closest_hdist = 0;
				closest_line = line;
				closest_idx = idx;
                // 优化点：找到在行内的了,直接退出循环
			}
			else
			{
				// Vertical distance from mid-line.
                // 与中线的垂直距离
				float avdist = fz_abs(vdist);

				// Horizontal distance from closest end-point
                // 与最近点的水平距离
				float ahdist = fz_min(fz_abs(hdist1), fz_abs(hdist2));

				if (avdist < hsize)
				{
					// Within extended line
					if (ahdist <= closest_hdist)
					{
						closest_vdist = 0;
						closest_hdist = ahdist;
						closest_line = line;
						closest_idx = idx;
					}
				}
				else
				{
					// Outside line
					// TODO: closest column?
					if (avdist <= closest_vdist)
					{
						closest_vdist = avdist;
						closest_line = line;
						closest_idx = idx;
					}
				}
			}
            // 累加字符数
			idx += line_length(line);
		}
	}

    // 找到了行,在查找行中的字符
	if (closest_line)
		return find_closest_in_line(closest_line, closest_idx, q);

	return 0;
}

struct callbacks
{
	void (*on_char)(fz_context *ctx, void *arg, fz_stext_line *ln, fz_stext_char *ch);
	void (*on_line)(fz_context *ctx, void *arg, fz_stext_line *ln);
	void *arg;
};

/**
 * 复制文本、获取下划线四边形都是调用该方法
 * @param ctx
 * @param page
 * @param a
 * @param b
 * @param cb
 */
static void
fz_enumerate_selection(fz_context *ctx, fz_stext_page *page, fz_point a, fz_point b, struct callbacks *cb)
{
	fz_stext_block *block;
	fz_stext_line *line;
	fz_stext_char *ch;
	int idx, start, end;
	int inside;

    // 从page block块中查找最近的位置,字符索引
	start = find_closest_in_page(page, a);
	end = find_closest_in_page(page, b);
    //__android_log_print(ANDROID_LOG_ERROR, "xzc", "fz_enumerate_selection,start = %d,end = %d",start,end);

	if (start > end)
		idx = start, start = end, end = idx;

	if (start == end)
		return;

	inside = 0;
	idx = 0;
    // 遍历块
	for (block = page->first_block; block; block = block->next)
	{
		if (block->type != FZ_STEXT_BLOCK_TEXT)
			continue;
        // 遍历块 中 行
		for (line = block->u.t.first_line; line; line = line->next)
		{
            // 遍历行 中 字符
			for (ch = line->first_char; ch; ch = ch->next)
			{
                //__android_log_print(ANDROID_LOG_ERROR, "xzc", "fz_enumerate_selection,line = %p,ch = %d",line,ch->c);
				if (!inside)
					if (idx == start)
						inside = 1;
				if (inside)
					cb->on_char(ctx, cb->arg, line, ch);
				if (++idx == end)
					return;
			}
			if (inside)
				cb->on_line(ctx, cb->arg, line);
		}
	}
}

fz_quad
fz_snap_selection(fz_context *ctx, fz_stext_page *page, fz_point *a, fz_point *b, int mode)
{
	fz_stext_block *block;
	fz_stext_line *line;
	fz_stext_char *ch;
	fz_quad handles;
	int idx, start, end;
	int pc;

	start = find_closest_in_page(page, *a);
	end = find_closest_in_page(page, *b);

	if (start > end)
		idx = start, start = end, end = idx;

	handles.ll = handles.ul = *a;
	handles.lr = handles.ur = *b;

	idx = 0;
	for (block = page->first_block; block; block = block->next)
	{
		if (block->type != FZ_STEXT_BLOCK_TEXT)
			continue;
		for (line = block->u.t.first_line; line; line = line->next)
		{
			pc = '\n';
			for (ch = line->first_char; ch; ch = ch->next)
			{
				if (idx <= start)
				{
					if (mode == FZ_SELECT_CHARS
						|| (mode == FZ_SELECT_WORDS && (pc == ' ' || pc == '\n'))
						|| (mode == FZ_SELECT_LINES && (pc == '\n')))
					{
						handles.ll = ch->quad.ll;
						handles.ul = ch->quad.ul;
						*a = ch->origin;
					}
				}
				if (idx >= end)
				{
					if (mode == FZ_SELECT_CHARS
						|| (mode == FZ_SELECT_WORDS && (ch->c == ' ')))
					{
						handles.lr = ch->quad.ll;
						handles.ur = ch->quad.ul;
						*b = ch->origin;
						return handles;
					}
					if (!ch->next)
					{
						handles.lr = ch->quad.lr;
						handles.ur = ch->quad.ur;
						*b = ch->quad.lr;
						return handles;
					}
				}
				pc = ch->c;
				++idx;
			}
		}
	}

	return handles;
}

/* Highlight selection */

struct highlight
{
	int len, cap;
	fz_quad *box;
	float hfuzz, vfuzz;
};

int same_point(fz_point a, fz_point b)
{
	int dx = fz_abs(a.x - b.x);
	int dy = fz_abs(a.y - b.y);
	return (dx < 0.1 && dy < 0.1);
}

int is_near(float hfuzz, float vfuzz, fz_point hdir, fz_point end, fz_point p1, fz_point p2)
{
	float v = fz_abs(linedist(end, fz_make_point(-hdir.y, hdir.x), p1));
	float d1 = fz_abs(linedist(end, hdir, p1));
	float d2 = fz_abs(linedist(end, hdir, p2));
	return (v < vfuzz && d1 < hfuzz && d1 < d2);
}

static void on_highlight_char(fz_context *ctx, void *arg, fz_stext_line *line, fz_stext_char *ch)
{
    //__android_log_print(ANDROID_LOG_ERROR, "xzc", "on_highlight_char,ch = %d",ch->c);
	struct highlight *hits = arg;
	float vfuzz = hits->vfuzz * ch->size;
	float hfuzz = hits->hfuzz * ch->size;
	fz_point dir = line->dir;

	// Skip zero-extent quads
	if (same_point(ch->quad.ll, ch->quad.lr))
		return;

	if (hits->len > 0)
	{
		fz_quad *end = &hits->box[hits->len-1];

        // 不需要拆分矩形,合并到前一个矩形即可
        // 水平方向
		if (is_near(hfuzz, vfuzz, dir, end->lr, ch->quad.ll, ch->quad.lr) &&
			is_near(hfuzz, vfuzz, dir, end->ur, ch->quad.ul, ch->quad.ur))
		{
			end->ur = ch->quad.ur;
			end->lr = ch->quad.lr;
			return;
		}

        // 垂直方向
		if (is_near(hfuzz, vfuzz, dir, end->ll, ch->quad.lr, ch->quad.ll) &&
			is_near(hfuzz, vfuzz, dir, end->ul, ch->quad.ur, ch->quad.ul))
		{
			end->ul = ch->quad.ul;
			end->ll = ch->quad.ll;
			return;
		}
	}

	if (hits->len < hits->cap)
		hits->box[hits->len++] = ch->quad;
}

static void on_highlight_line(fz_context *ctx, void *arg, fz_stext_line *line)
{
    __android_log_print(ANDROID_LOG_ERROR, "xzc", "on_highlight_line");
}

int
fz_highlight_selection(fz_context *ctx, fz_stext_page *page, fz_point a, fz_point b, fz_quad *quads, int max_quads)
{
	struct callbacks cb;
	struct highlight hits;

	hits.len = 0;
	hits.cap = max_quads;
	hits.box = quads;
    // 水平方向,间隔多大,就拆分四边形
    // 设置为0,每一个字符单独为一个矩形
	hits.hfuzz = 0.5f; /* merge large gaps */
	hits.vfuzz = 0.1f;

    // 回调
	cb.on_char = on_highlight_char;
	cb.on_line = on_highlight_line;
	cb.arg = &hits;

	fz_enumerate_selection(ctx, page, a, b, &cb);

	return hits.len;
}

/* Copy selection */

static void on_copy_char(fz_context *ctx, void *arg, fz_stext_line *line, fz_stext_char *ch)
{
	fz_buffer *buffer = arg;
	int c = ch->c;
	if (c < 32)
		c = FZ_REPLACEMENT_CHARACTER;
	fz_append_rune(ctx, buffer, c);
}

static void on_copy_line_crlf(fz_context *ctx, void *arg, fz_stext_line *line)
{
	fz_buffer *buffer = arg;
	fz_append_byte(ctx, buffer, '\r');
	fz_append_byte(ctx, buffer, '\n');
}

static void on_copy_line_lf(fz_context *ctx, void *arg, fz_stext_line *line)
{
	fz_buffer *buffer = arg;
	fz_append_byte(ctx, buffer, '\n');
}

char *
fz_copy_selection(fz_context *ctx, fz_stext_page *page, fz_point a, fz_point b, int crlf)
{
	struct callbacks cb;
	fz_buffer *buffer;
	unsigned char *s;

	buffer = fz_new_buffer(ctx, 1024);
	fz_try(ctx)
	{
		cb.on_char = on_copy_char;
		cb.on_line = crlf ? on_copy_line_crlf : on_copy_line_lf;
        // 在回调中,保存字符
		cb.arg = buffer;

		fz_enumerate_selection(ctx, page, a, b, &cb);
        // 字符串追加结束符
		fz_terminate_buffer(ctx, buffer);
	}
	fz_catch(ctx)
	{
		fz_drop_buffer(ctx, buffer);
		fz_rethrow(ctx);
	}
    // 提取数据到s
	fz_buffer_extract(ctx, buffer, &s); /* take over the data */
    __android_log_print(ANDROID_LOG_ERROR, "xzc", "fz_copy_selection,s = %s",s);
	fz_drop_buffer(ctx, buffer);
	return (char*)s;
}

char *
fz_copy_rectangle(fz_context *ctx, fz_stext_page *page, fz_rect area, int crlf)
{
	fz_stext_block *block;
	fz_stext_line *line;
	fz_stext_char *ch;
	fz_buffer *buffer;
	unsigned char *s;

	int need_new_line = 0;

	buffer = fz_new_buffer(ctx, 1024);
	fz_try(ctx)
	{
		for (block = page->first_block; block; block = block->next)
		{
			if (block->type != FZ_STEXT_BLOCK_TEXT)
				continue;
			for (line = block->u.t.first_line; line; line = line->next)
			{
				int line_had_text = 0;
				for (ch = line->first_char; ch; ch = ch->next)
				{
					fz_rect r = fz_rect_from_quad(ch->quad);
					if (!fz_is_empty_rect(fz_intersect_rect(r, area)))
					{
						line_had_text = 1;
						if (need_new_line)
						{
							fz_append_string(ctx, buffer, crlf ? "\r\n" : "\n");
							need_new_line = 0;
						}
						fz_append_rune(ctx, buffer, ch->c < 32 ? FZ_REPLACEMENT_CHARACTER : ch->c);
					}
				}
				if (line_had_text)
					need_new_line = 1;
			}
		}
		fz_terminate_buffer(ctx, buffer);
	}
	fz_catch(ctx)
	{
		fz_drop_buffer(ctx, buffer);
		fz_rethrow(ctx);
	}

	fz_buffer_extract(ctx, buffer, &s); /* take over the data */
	fz_drop_buffer(ctx, buffer);
	return (char*)s;
}

/* String search */

static inline int canon(int c)
{
	// Map full-width ASCII forms to ASCII:
	// U+FF01 .. U+FF5E => U+0021 .. U+007E
	if (c >= 0xFF01 && c <= 0xFF5E)
		c = c - 0xFF01 + 0x21;

	if (c == 0xA0 || c == 0x2028 || c == 0x2029)
		return ' ';
	if (c == '\r' || c == '\n' || c == '\t')
		return ' ';

	return fz_toupper(c);
}

static inline int chartocanon(int *c, const char *s)
{
	int n = fz_chartorune(c, s);
	*c = canon(*c);
	return n;
}

static const char *match_string(const char *h, const char *n)
{
	int hc, nc;
	const char *e = h;
	h += chartocanon(&hc, h);
	n += chartocanon(&nc, n);
	while (hc == nc)
	{
		e = h;
		if (hc == ' ')
			do
				h += chartocanon(&hc, h);
			while (hc == ' ');
		else
			h += chartocanon(&hc, h);
		if (nc == ' ')
			do
				n += chartocanon(&nc, n);
			while (nc == ' ');
		else
			n += chartocanon(&nc, n);
	}
	return nc == 0 ? e : NULL;
}

static const char *find_string(const char *s, const char *needle, const char **endp)
{
	const char *end;
	while (*s)
	{
		end = match_string(s, needle);
		if (end)
			return *endp = end, s;
		++s;
	}
	return *endp = NULL, NULL;
}

struct search_data
{
	/* Number of hits so far.*/
    // 四边形个数
    // quads数组填充长度
	int count_quads;
    // 有几个搜索结果个数
	int count_hits;
    // quads数组容量
	int max_quads;
    // 标识 quads数组是否填充有数据, 及当前填充位置
	int quad_fill;
	fz_quad locals[32];
    // 数组, 初始值会指向locals,会动态扩容
	fz_quad *quads;
    // 水平间距、垂直间距, 系数 与字符大小相乘得到间距
	float hfuzz, vfuzz;
	fz_search_callback_fn *cb;
    // JNIEnv环境变量、、错误码
	void *opaque;
};

/**
 *
 * @param ctx
 * @param hits
 * @param line 所在行
 * @param ch 当前字符
 * @param is_at_start
 * @return
 */
static int hit_char(fz_context *ctx, struct search_data *hits, fz_stext_line *line, fz_stext_char *ch, int is_at_start)
{
    // 垂直间隙
	float vfuzz = ch->size * hits->vfuzz;
    // 水平间隙
	float hfuzz = ch->size * hits->hfuzz;

	/* Can we continue an existing quad? */
    // 第2个字符开始
	if (hits->quad_fill > 0 && !is_at_start)
	{
        // 前一个字符的quads
		fz_quad *end = &hits->quads[hits->quad_fill-1];
        // 判断有没换行
        // 前后字符水平间隙(前字符下右 与 后字符下左)
        // 前后字符垂直间隙(前字符下右 与 后字符下左)
        // 前后字符水平间隙(前字符上右 与 后字符上左)
        // 前后字符垂直间隙(前字符上右 与 后字符上左)
		if (hdist(&line->dir, &end->lr, &ch->quad.ll) < hfuzz
			&& vdist(&line->dir, &end->lr, &ch->quad.ll) < vfuzz
			&& hdist(&line->dir, &end->ur, &ch->quad.ul) < hfuzz
			&& vdist(&line->dir, &end->ur, &ch->quad.ul) < vfuzz)
		{
			/* Yes */
            // 未换行,不用追加四边形, 给现有四边形扩边即可
            // 一个搜索结果可能有多个四边形
            //  1.字符串太长, 换行的话,一个搜索结果 有多个四边形
            //  2.文字大小不一样
			end->ur = ch->quad.ur;
			end->lr = ch->quad.lr;
            // 不用保存
			return 0;
		}
	}

    // 上一个查找结果处理完了, 新的查找结果了
	if (is_at_start && hits->quad_fill > 0)
	{
		/* Send the quads we have queued. */
		hits->count_hits++;
        // 调用 回调函数 hit_callback, 将结果添加到 ArrayList中
		if (hits->cb && hits->cb(ctx, hits->opaque, hits->quad_fill, hits->quads))
			return 1;
        // 从头开始填充
        // 但count_quads没有重置,依旧累计所有搜索结果的所有四边形个数
		hits->quad_fill = 0;
	}

    // 扩容
	if (hits->quad_fill == hits->max_quads)
	{
        // 2倍扩容
        // max_quads为quads数组长度
		int newmax = hits->max_quads * 2;
        // 初始值quads指向locals数组开头
		if (hits->quads == hits->locals)
		{
            // 开启新数组
			hits->quads = fz_malloc(ctx, sizeof(hits->quads[0]) * newmax);
            // 将locals数组数据拷贝过去
			memcpy(hits->quads, hits->locals, sizeof(hits->quads[0]) * nelem(hits->locals));
		}
		else
		{
			hits->quads = fz_realloc(ctx, hits->quads, sizeof(hits->quads[0]) * newmax);
		}
		hits->max_quads = newmax;
	}
    // 保存该字符的quad
	hits->quads[hits->quad_fill++] = ch->quad;
	hits->count_quads++;

	return 0;
}

int
fz_search_stext_page_cb(fz_context *ctx, fz_stext_page *page, const char *needle, fz_search_callback_fn *cb, void *opaque)
{
	struct search_data hits;
	fz_stext_block *block;
	fz_stext_line *line;
	fz_stext_char *ch;
	fz_buffer *buffer;
	const char *haystack, *begin, *end;
	int c, inside;

	if (strlen(needle) == 0)
		return 0;

	hits.count_quads = 0;
	hits.count_hits = 0;
	hits.quad_fill = 0;
	hits.max_quads = nelem(hits.locals);
    // quads指向locals数组开头
	hits.quads = hits.locals;
	hits.hfuzz = 0.2f; /* merge kerns but not large gaps */
	hits.vfuzz = 0.1f;
    // 搜索回调 hit_callback
	hits.cb = cb;
	hits.opaque = opaque;

    // 将该page文本内容保存在buffer中
	buffer = fz_new_buffer_from_stext_page(ctx, page);
	fz_try(ctx)
	{
        // 加上字符串 结束符 \0 返回字符串起点haystack
		haystack = fz_string_from_buffer(ctx, buffer);
        // 字符串查找,返回开始位置begin、结束位置end
		begin = find_string(haystack, needle, &end);
		if (!begin)
			goto no_more_matches;

		inside = 0;
        // 查找 搜索到的字符串 在哪个文本块
        // 遍历page文本块
		for (block = page->first_block; block; block = block->next)
		{
			if (block->type != FZ_STEXT_BLOCK_TEXT)
				continue;
            // 遍历该文本块 所有行
			for (line = block->u.t.first_line; line; line = line->next)
			{
                // 遍历该行 所有字符
                // haystack 相应递增
				for (ch = line->first_char; ch; ch = ch->next)
				{
try_new_match:
					if (!inside)
					{
                        // 说明查找的字符串在 当前文本块
						if (haystack >= begin)
							inside = 1;
					}
					if (inside)
					{
						if (haystack < end)
						{
                            // 添加搜索结果
							if (hit_char(ctx, &hits, line, ch, haystack == begin))
								goto no_more_matches;
						}
						else
						{
							inside = 0;
                            // 基于当前haystack位置 再次查找字符串
							begin = find_string(haystack, needle, &end);
							if (!begin)
								goto no_more_matches;
							else
								goto try_new_match;
						}
					}
                    // haystack 递增
                    // 根据字符占几字节, 跳过该字符
					haystack += fz_chartorune(&c, haystack);
				}
				assert(*haystack == '\n');
				++haystack;
			}
			assert(*haystack == '\n');
			++haystack;
		}
no_more_matches:
		/* Send the quads we have queued. */
		if (hits.quad_fill)
		{
			hits.count_hits++;
			if (hits.cb)
				(void)hits.cb(ctx, hits.opaque, hits.quad_fill, hits.quads);
		}
	}
	fz_always(ctx)
	{
		fz_drop_buffer(ctx, buffer);
		if (hits.quads != hits.locals)
			fz_free(ctx, hits.quads);
	}
	fz_catch(ctx)
		fz_rethrow(ctx);

	return hits.count_hits;
}

typedef struct
{
	int *hit_mark;
	fz_quad *quads;
	int max_quads;
	int fill;
	int hit;
} oldsearch_data;

static int
oldsearch_cb(fz_context *ctx, void *opaque, int num_quads, fz_quad *quads)
{
	oldsearch_data *data = (oldsearch_data *)opaque;
	int i;
	int hit = data->hit++;

	for (i = 0; i < num_quads; i++)
	{
		if (data->fill == data->max_quads)
			break;
		if (data->hit_mark)
			data->hit_mark[data->fill] = hit;
		data->quads[data->fill] = quads[i];
		data->fill++;
	}

	/* We never return 1 here, even if we fill up the buffer, as we
	 * want the old API to get the correct total number of quads. */
	return 0;
}

int
fz_search_stext_page(fz_context *ctx, fz_stext_page *page, const char *needle, int *hit_mark, fz_quad *quads, int max_quads)
{
	oldsearch_data data;

	data.hit_mark = hit_mark;
	data.quads = quads;
	data.max_quads = max_quads;
	data.fill = 0;
	data.hit = 0;
	(void)fz_search_stext_page_cb(ctx, page, needle, oldsearch_cb, &data);
	return data.fill; /* Return the number of quads we have read */
}
