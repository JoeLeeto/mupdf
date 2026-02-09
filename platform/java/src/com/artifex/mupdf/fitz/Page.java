// Copyright (C) 2004-2023 Artifex Software, Inc.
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

public class Page
{
	static {
		Context.init();
	}

	public static final int MEDIA_BOX = 0;
	public static final int CROP_BOX = 1;
	public static final int BLEED_BOX = 2;
	public static final int TRIM_BOX = 3;
	public static final int ART_BOX = 4;
	public static final int UNKNOWN_BOX = 5;

	private long pointer;

	protected native void finalize();

	public void destroy() {
		finalize();
	}

	protected Page(long p) {
		pointer = p;
	}

	private native Rect getBoundsNative(int box);

	public Rect getBounds(int box) {
		return getBoundsNative(box);
	}

	/**
	 * page范围
	 * @return
	 */
	public Rect getBounds() {
		return getBoundsNative(Page.CROP_BOX);
	}

	public native void run(Device dev, Matrix ctm, Cookie cookie);

	/**
	 * 渲染内容
	 * @param dev
	 * @param ctm
	 * @param cookie
	 */
	public native void runPageContents(Device dev, Matrix ctm, Cookie cookie);

	/**
	 * 渲染注释
	 * @param dev
	 * @param ctm
	 * @param cookie
	 */
	public native void runPageAnnots(Device dev, Matrix ctm, Cookie cookie);

	/**
	 * 渲染小部件
	 * @param dev
	 * @param ctm
	 * @param cookie
	 */
	public native void runPageWidgets(Device dev, Matrix ctm, Cookie cookie);

	public void run(Device dev, Matrix ctm) {
		run(dev, ctm, null);
	}

	public native Link[] getLinks();

	public native Pixmap toPixmap(Matrix ctm, ColorSpace cs, boolean alpha, boolean showExtras);
	public Pixmap toPixmap(Matrix ctm, ColorSpace cs, boolean alpha) {
		return toPixmap(ctm, cs, alpha, true);
	}

	/**
	 * 将PDF文档的绘制命令 转换成 工程命令(编辑Bitmap的命令),保存在 fz_list_device->list 链表集合中
	 * 用于显示
	 * @param showExtras
	 * @return
	 */
	public native DisplayList toDisplayList(boolean showExtras);
	public DisplayList toDisplayList() {
		return toDisplayList(true);
	}

	/**
	 * 执行PDF文档的绘制命令 转换成 结构化(标识了每个字符、行、文本块的坐标)的文件块,保存在 fz_stext_page中
	 * 用于查找
	 * @param options 选项字符串，stext-device.c -> fz_stext_options_usage 有介绍
	 *                如：preserve-ligatures=yes,preserve-whitespace=yes
	 *                preserve-whitespace:保存空白字符，不要将所有空白转换为空格字符
	 *                inhibit-spaces：不要在文本中的空格之间添加空格
	 * 				“inhibit-spaces：禁止空格：不要在文本中的空格之间添加空格”
	 * 				“preserve-images:保留图像：在输出中保留图像”
	 * 				“preserve-ligatures：保留连字：不要将连字扩展为组成字符”
	 * 				“preserve-whitespace:保留空白：不要将所有空白转换为空格字符”
	 * 				“preserve-spans：保留跨距：不要合并同一行上的跨距”
	 * 				“dehyphenate：尝试连接连字符的单词”
	 * 				“use-cid-for-unknown-unicode:对未知的unicode使用cid：如果正常映射失败，则从cid猜测unicode”
	 * 				“clip：不包括完全剪辑的文本”
	 * 				“structured=no：不收集结构数据”
	 * 				“accurate-bboxes=no：根据轮廓计算字符bboxes,【【【会导致字符范围扩大，画下划线时偏离太多】】】”
	 * 				“vectors=no：在输出中包含向量bbox”
	 * 				“segment=no：不要尝试分割页面”
	 * @return
	 */
	public native StructuredText toStructuredText(String options);
	public StructuredText toStructuredText() {
		return toStructuredText(null); // 默认
		//return toStructuredText("preserve-spans=yes");
		//return toStructuredText("preserve-whitespace=yes,preserve-spans=yes,accurate-bboxes=yes");
	}

	/**
	 * 搜索当前页
	 * 可以有多个搜索结果
	 * 	一个搜索结果可能有多个四边形
	 * 	1.字符串太长, 换行的话,一个搜索结果 有多个四边形
	 * 	2.文字大小不一样
	 * @param needle 关键字
	 * @return
	 */
	public native Quad[][] search(String needle);

	/**
	 * 转换成html
	 * @return
	 */
	public native byte[] textAsHtml();

	public native Document getDocument();

	/**
	 * 创建跳转外部链接的超链接
	 * @param bbox
	 * @param uri
	 * @return
	 */
	public native Link createLink(Rect bbox, String uri);
	public Link createLink(Rect bbox, LinkDestination dest) {
		return createLink(bbox, getDocument().formatLinkURI(dest));
	}
	public native void deleteLink(Link link);

	public native String getLabel();
}
