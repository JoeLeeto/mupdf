// Copyright (C) 2004-2022 Artifex Software, Inc.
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

package com.artifex.mupdf.fitz;

public class Font
{
	static {
		Context.init();
	}

	// 简单编码、拉丁语
	public static final int SIMPLE_ENCODING_LATIN = 0;
	// 里拉
	public static final int SIMPLE_ENCODING_GREEK = 1;
	// 西里尔
	public static final int SIMPLE_ENCODING_CYRILLIC = 2;

	public static final int ADOBE_CNS = 0;
	public static final int ADOBE_GB = 1;
	public static final int ADOBE_JAPAN = 2;
	public static final int ADOBE_KOREA = 3;

	private long pointer;

	protected native void finalize();

	public void destroy() {
		finalize();
	}

	/**
	 * 创建字体
	 * @param name
	 * @param face_index
	 *   	  某些字体格式允许多个字体 嵌入在单个文件中。
	 * 		  此索引告诉您要加载哪个人脸。一 如果其值太大，则返回错误。
	 * 		  不过，索引 0 始终有效。
	 * @return
	 */
	private native long newNative(String name, int face_index);

	private Font(long p) {
		pointer = p;
	}

	public Font(String name, int index) {
		pointer = newNative(name, index);
	}

	public Font(String name) {
		pointer = newNative(name, 0);
	}

	public native String getName();

	/**
	 * 编码字符,使用该字体写入pdf的字符,都要经过编码后保存 (编码,即返回字体文件中,字形的索引)
	 * 解码时,配合ToUnicode解码
	 * @param unicode 字符的unicode编码
	 * @return 0,失败 即字体文件中没有对应编码字符的字形; 非0 成功
	 */
	public native int encodeCharacter(int unicode);

	/**
	 * 根据字形索引,获取对应字符的宽度
	 * @param glyph 字体文件中字符索引,即 encodeCharacter编码后的值
	 * @param wmode 书写方向
	 * @return
	 */
	public native float advanceGlyph(int glyph, boolean wmode);

	public float advanceGlyph(int glyph) {
		return advanceGlyph(glyph, false);
	}

	public String toString() {
		return "Font(" + getName() + ")";
	}
}
