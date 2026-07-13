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

package com.artifex.mupdf.fitz;

import java.util.Date;
import java.util.Objects;

/**
 * 注释编辑类
 *
 */
public class PDFAnnotation
{
	static {
		Context.init();
	}

	private long pointer;

	/**
	 * 原生对象清理函数。
	 */
	protected native void finalize();

	/**
	 * 销毁注释对象，释放关联的底层资源。
	 */
	public void destroy() {
		finalize();
	}

	protected PDFAnnotation(long p) {
		pointer = p;
	}

	@Override
	public boolean equals(Object obj) {
		if (!(obj instanceof PDFAnnotation))
			return false;
		PDFAnnotation other = (PDFAnnotation) obj;
		return (this.pointer == other.pointer);
	}

	@Override
	public int hashCode() {
		return Objects.hash(pointer);
	}

	/**
	 * 绘制注释内容。
	 * @param dev 绘制设备。
	 * @param ctm 变换矩阵。
	 * @param cookie 用于控制和监视渲染过程。
	 */
	public native void run(Device dev, Matrix ctm, Cookie cookie);

	/**
	 * 将注释渲染为 Pixmap。
	 * @param ctm 变换矩阵。
	 * @param colorspace 颜色空间。
	 * @param alpha 是否包含透明通道。
	 * @return 渲染出的像素图。
	 */
	public native Pixmap toPixmap(Matrix ctm, ColorSpace colorspace, boolean alpha);

	/**
	 * 获取注释的边界矩形。
	 * @return 边界矩形。
	 */
	public native Rect getBounds();

	/**
	 * 将注释转换为显示列表。
	 * @return 显示列表对象。
	 */
	public native DisplayList toDisplayList();

	/* IMPORTANT: Keep in sync with mupdf/pdf/annot.h */
	public static final int TYPE_TEXT = 0;
	public static final int TYPE_LINK = 1;
	public static final int TYPE_FREE_TEXT = 2;
	public static final int TYPE_LINE = 3;
	public static final int TYPE_SQUARE = 4;
	public static final int TYPE_CIRCLE = 5;
	public static final int TYPE_POLYGON = 6;
	public static final int TYPE_POLY_LINE = 7;
	public static final int TYPE_HIGHLIGHT = 8;
	public static final int TYPE_UNDERLINE = 9;
	public static final int TYPE_SQUIGGLY = 10;
	public static final int TYPE_STRIKE_OUT = 11;
	public static final int TYPE_REDACT = 12;
	public static final int TYPE_STAMP = 13;
	public static final int TYPE_CARET = 14;
	public static final int TYPE_INK = 15;
	public static final int TYPE_POPUP = 16;
	public static final int TYPE_FILE_ATTACHMENT = 17;
	public static final int TYPE_SOUND = 18;
	public static final int TYPE_MOVIE = 19;
	public static final int TYPE_RICH_MEDIA = 20;
	public static final int TYPE_WIDGET = 21;
	public static final int TYPE_SCREEN = 22;
	public static final int TYPE_PRINTER_MARK = 23;
	public static final int TYPE_TRAP_NET = 24;
	// 水印
	public static final int TYPE_WATERMARK = 25;
	public static final int TYPE_3D = 26;
	public static final int TYPE_PROJECTION = 27;
	public static final int TYPE_UNKNOWN = -1;

	public static final int LINE_ENDING_NONE = 0;
	public static final int LINE_ENDING_SQUARE = 1;
	public static final int LINE_ENDING_CIRCLE = 2;
	public static final int LINE_ENDING_DIAMOND = 3;
	public static final int LINE_ENDING_OPEN_ARROW = 4;
	public static final int LINE_ENDING_CLOSED_ARROW = 5;
	public static final int LINE_ENDING_BUTT = 6;
	public static final int LINE_ENDING_R_OPEN_ARROW = 7;
	public static final int LINE_ENDING_R_CLOSED_ARROW = 8;
	public static final int LINE_ENDING_SLASH = 9;

	public static final int BORDER_STYLE_SOLID = 0;
	public static final int BORDER_STYLE_DASHED = 1;
	public static final int BORDER_STYLE_BEVELED = 2;
	public static final int BORDER_STYLE_INSET = 3;
	public static final int BORDER_STYLE_UNDERLINE = 4;

	public static final int BORDER_EFFECT_NONE = 0;
	public static final int BORDER_EFFECT_CLOUDY = 1;

	public static final int IS_INVISIBLE = 1 << (1-1);
	public static final int IS_HIDDEN = 1 << (2-1);
	public static final int IS_PRINT = 1 << (3-1);
	public static final int IS_NO_ZOOM = 1 << (4-1);
	public static final int IS_NO_ROTATE = 1 << (5-1);
	public static final int IS_NO_VIEW = 1 << (6-1);
	public static final int IS_READ_ONLY = 1 << (7-1);
	public static final int IS_LOCKED = 1 << (8-1);
	public static final int IS_TOGGLE_NO_VIEW = 1 << (9-1);
	public static final int IS_LOCKED_CONTENTS = 1 << (10-1);

	public static final int IT_DEFAULT = 0;
	public static final int IT_FREETEXT_CALLOUT = 1;
	public static final int IT_FREETEXT_TYPEWRITER = 2;
	public static final int IT_LINE_ARROW = 3;
	public static final int IT_LINE_DIMENSION = 4;
	public static final int IT_POLYLINE_DIMENSION = 5;
	public static final int IT_POLYGON_CLOUD = 6;
	public static final int IT_POLYGON_DIMENSION = 7;
	public static final int IT_STAMP_IMAGE = 8;
	public static final int IT_STAMP_SNAPSHOT = 9;
	public static final int IT_UNKNOWN = 255;

	/**
	 * 获取注释类型（如 TYPE_TEXT, TYPE_HIGHLIGHT 等）。
	 * @return 类型常量值。
	 */
	public native int getType();

	/**
	 * 获取注释标志位（控制可见性、只读等）。
	 * @return 标志位整数。
	 */
	public native int getFlags();

	/**
	 * 设置注释标志位。
	 * @param flags 标志位整数（如 IS_PRINT, IS_HIDDEN 等）。
	 */
	public native void setFlags(int flags);

	/**
	 * 获取注释的文本内容。
	 * @return 文本内容字符串。
	 */
	public native String getContents();

	/**
	 * 设置注释的文本内容。
	 * @param contents 文本内容。
	 */
	public native void setContents(String contents);

	/**
	 * 获取注释颜色（通常为 RGB）。
	 * @return 包含颜色分量的浮点数组。
	 */
	public native float[] getColor();

	/**
	 * 设置注释颜色。
	 * @param color 颜色分量数组。
	 */
	public native void setColor(float[] color);

	/**
	 * 获取注释的不透明度。
	 * @return 0.0 到 1.0 之间的值。
	 */
	public native float getOpacity();

	/**
	 * 设置注释的不透明度。
	 * @param opacity 0.0 到 1.0 之间的值。
	 */
	public native void setOpacity(float opacity);

	protected native long getCreationDateNative();
	protected native void setCreationDate(long time);
	protected native long getModificationDateNative();
	protected native void setModificationDate(long time);

	/**
	 * 获取注释创建日期。
	 */
	public Date getCreationDate() {
		return new Date(getCreationDateNative());
	}

	/**
	 * 设置注释创建日期。
	 */
	public void setCreationDate(Date date) {
		setCreationDate(date.getTime());
	}

	/**
	 * 获取注释修改日期。
	 */
	public Date getModificationDate() {
		return new Date(getModificationDateNative());
	}

	/**
	 * 设置注释修改日期。
	 */
	public void setModificationDate(Date date) {
		setModificationDate(date.getTime());
	}

	/**
	 * 检查注释是否有矩形坐标。
	 */
	public native boolean hasRect();

	/**
	 * 获取注释的矩形坐标。
	 */
	public native Rect getRect();
	/**
	 * 设置注释在页面上的坐标矩形。
	 * @param rect 矩形坐标。
	 */
	public native void setRect(Rect rect);

	/**
	 * 检查是否有内部填充颜色。
	 */
	public native boolean hasInteriorColor();

	/**
	 * 获取内部填充颜色。
	 */
	public native float[] getInteriorColor();

	/**
	 * 设置内部填充颜色。
	 * @param color 颜色分量数组。
	 */
	public native void setInteriorColor(float[] color);

	/**
	 * 检查是否有作者属性。
	 */
	public native boolean hasAuthor();

	/**
	 * 获取作者名称。
	 */
	public native String getAuthor();

	/**
	 * 设置作者名称。
	 * @param author 作者名。
	 */
	public native void setAuthor(String author);

	/**
	 * 检查是否有线端点样式。
	 */
	public native boolean hasLineEndingStyles();

	/**
	 * 获取线端点样式（起点和终点）。
	 */
	public native int[] getLineEndingStyles();

	/**
	 * 设置线端点样式。
	 * @param startStyle 起点样式（如 LINE_ENDING_SQUARE）。
	 * @param endStyle 终点样式。
	 */
	public native void setLineEndingStyles(int startStyle, int endStyle);

	/**
	 * 设置线端点样式。
	 * @param styles 包含两个样式的数组。
	 */
	public void setLineEndingStyles(int[] styles) {
		setLineEndingStyles(styles[0], styles[1]);
	}

	/**
	 * 检查是否有边框。
	 */
	public native boolean hasBorder();

	/**
	 * 获取边框样式。
	 */
	public native int getBorderStyle();

	/**
	 * 设置边框样式。
	 */
	public native void setBorderStyle(int style);

	/**
	 * 获取边框宽度。
	 */
	public native float getBorderWidth();

	/**
	 * 设置边框宽度。
	 */
	public native void setBorderWidth(float width);

	/**
	 * 获取虚线边框的分段数量。
	 */
	public native int getBorderDashCount();

	/**
	 * 获取指定索引处的虚线分段长度。
	 */
	public native float getBorderDashItem(int i);

	/**
	 * 清除虚线样式。
	 */
	public native void clearBorderDash();

	/**
	 * 添加虚线分段。
	 */
	public native void addBorderDashItem(float length);

	/**
	 * 设置虚线模式数组。
	 */
	public void setBorderDashPattern(float[] dash_pattern)
	{
		clearBorderDash();
		for (float length : dash_pattern)
			addBorderDashItem(length);
	}

	/**
	 * 检查是否有边框效果（如云状边框）。
	 */
	public native boolean hasBorderEffect();

	/**
	 * 获取边框效果类型。
	 */
	public native int getBorderEffect();

	/**
	 * 设置边框效果。
	 */
	public native void setBorderEffect(int effect);

	/**
	 * 获取边框效果强度。
	 */
	public native float getBorderEffectIntensity();

	/**
	 * 设置边框效果强度。
	 */
	public native void setBorderEffectIntensity(float intensity);

	/**
	 * 检查是否有四边形区域（用于文本标记）。
	 */
	public native boolean hasQuadPoints();

	/**
	 * 获取四边形数量。
	 */
	public native int getQuadPointCount();

	/**
	 * 获取指定的四边形。
	 */
	public native Quad getQuadPoint(int i);

	/**
	 * 清除所有四边形。
	 */
	public native void clearQuadPoints();

	/**
	 * 添加四边形。
	 */
	public native void addQuadPoint(Quad q);

	/**
	 * 获取所有四边形。
	 */
	public Quad[] getQuadPoints() {
		int n = getQuadPointCount();
		Quad[] list = new Quad[n];
		for (int i = 0; i < n; ++i)
			list[i] = getQuadPoint(i);
		return list;
	}

	/**
	 * 设置四边形列表。
	 */
	public void setQuadPoints(Quad[] quadPoints) {
		clearQuadPoints();
		for (Quad q : quadPoints)
			addQuadPoint(q);
	}

	/**
	 * 检查是否有顶点（用于折线、多边形）。
	 */
	public native boolean hasVertices();

	/**
	 * 获取顶点数量。
	 */
	public native int getVertexCount();

	/**
	 * 获取指定索引的顶点坐标。
	 */
	public native Point getVertex(int i);

	/**
	 * 清除所有顶点。
	 */
	public native void clearVertices();

	/**
	 * 添加顶点。
	 */
	public native void addVertex(float x, float y);

	/**
	 * 添加顶点。
	 */
	public void addVertex(Point p) {
		addVertex(p.x, p.y);
	}

	/**
	 * 获取所有顶点。
	 */
	public Point[] getVertices() {
		int n = getVertexCount();
		Point[] list = new Point[n];
		for (int i = 0; i < n; ++i)
			list[i] = getVertex(i);
		return list;
	}

	/**
	 * 设置顶点列表。
	 */
	public void setVertices(Point[] vertices) {
		clearVertices();
		for (Point p : vertices)
			addVertex(p);
	}

	/**
	 * 检查是否有墨迹列表（用于手写注释）。
	 */
	public native boolean hasInkList();

	/**
	 * 获取墨迹笔划数量。
	 */
	public native int getInkListCount();

	/**
	 * 获取指定笔划中的顶点数量。
	 */
	public native int getInkListStrokeCount(int i);

	/**
	 * 获取指定笔划中指定索引的顶点。
	 */
	public native Point getInkListStrokeVertex(int i, int k);

	/**
	 * 清除墨迹列表。
	 */
	public native void clearInkList();

	/**
	 * 添加新的墨迹笔划。
	 */
	public native void addInkListStroke();

	/**
	 * 向当前墨迹笔划添加顶点。
	 */
	public native void addInkListStrokeVertex(float x, float y);

	/**
	 * 向当前墨迹笔划添加顶点。
	 */
	public void addInkListStrokeVertex(Point p) {
		addInkListStrokeVertex(p.x, p.y);
	}

	/**
	 * 添加一个完整的笔划。
	 */
	public void addInkList(Point[] stroke) {
		addInkListStroke();
		for (Point p : stroke)
			addInkListStrokeVertex(p);
	}

	/**
	 * 设置完整的墨迹列表。
	 */
	public void setInkList(Point[][] inkList) {
		clearInkList();
		for (Point[] stroke : inkList) {
			addInkListStroke();
			for (Point p : stroke)
				addInkListStrokeVertex(p);
		}
	}

	/**
	 * 获取墨迹列表数据。
	 */
	public Point[][] getInkList() {
		int i, k, n, m = getInkListCount();
		Point[][] list = new Point[m][];
		for (i = 0; i < m; ++i) {
			n = getInkListStrokeCount(i);
			list[i] = new Point[n];
			for (k = 0; k < n; ++k)
				list[i][k] = getInkListStrokeVertex(i, k);
		}
		return list;
	}

	/**
	 * 检查是否有标注线。
	 */
	public native boolean hasCallout();

	/**
	 * 获取标注样式。
	 */
	public native int getCalloutStyle();

	/**
	 * 设置标注样式。
	 */
	public native void setCalloutStyle(int s);

	/**
	 * 获取标注点坐标。
	 */
	public native Point getCalloutPoint();

	/**
	 * 设置标注点坐标。
	 */
	public native void setCalloutPoint(Point p);

	/**
	 * 获取标注线段。
	 */
	public native Point[] getCalloutLine();

	/**
	 * 设置标注线段坐标。
	 */
	public native void setCalloutLineNative(int n, Point a, Point b, Point c);

	/**
	 * 清除标注线。
	 */
	public void setCalloutLine() {
		setCalloutLineNative(0, null, null, null);
	}

	/**
	 * 设置标注线（支持 2 或 3 个点）。
	 */
	public void setCalloutLine(Point[] line) {
		if (line.length == 0)
			setCalloutLineNative(0, null, null, null);
		else if (line.length == 2)
			setCalloutLineNative(2, line[0], line[1], null);
		else if (line.length == 3)
			setCalloutLineNative(3, line[0], line[1], line[2]);
		else
			throw new IllegalArgumentException("Callout Line must have 0, 2, or 3 points.");
	}

	/**
	 * 检查是否有图标（用于文本、文件附件等注释）。
	 */
	public native boolean hasIcon();

	/**
	 * 获取图标名称。
	 */
	public native String getIcon();

	/**
	 * 设置图标名称。
	 */
	public native void setIcon(String icon);

	/**
	 * 检查是否有弹出窗口。
	 */
	public native boolean hasPopup();

	/**
	 * 获取弹出窗口矩形。
	 */
	public native Rect getPopup();

	/**
	 * 设置弹出窗口矩形。
	 */
	public native void setPopup(Rect rect);

	/**
	 * 检查是否有打开状态。
	 */
	public native boolean hasOpen();

	/**
	 * 获取是否处于打开（展开）状态。
	 */
	public native boolean getIsOpen();

	/**
	 * 设置打开（展开）状态。
	 */
	public native void setIsOpen(boolean open);

	/**
	 * 检查是否有直线。
	 */
	public native boolean hasLine();

	/**
	 * 获取直线端点。
	 */
	public native Point[] getLine();

	/**
	 * 设置直线端点。
	 */
	public native void setLine(Point a, Point b);

	/**
	 * 获取引线长度。
	 */
	public native float getLineLeader();

	/**
	 * 设置引线长度。
	 */
	public native void setLineLeader(float length);

	/**
	 * 获取引线延伸长度。
	 */
	public native float getLineLeaderExtension();

	/**
	 * 设置引线延伸长度。
	 */
	public native void setLineLeaderExtension(float extension);

	/**
	 * 获取引线偏移量。
	 */
	public native float getLineLeaderOffset();

	/**
	 * 设置引线偏移量。
	 */
	public native void setLineLeaderOffset(float offset);

	/**
	 * 获取是否显示直线标题。
	 */
	public native boolean getLineCaption();

	/**
	 * 设置是否显示直线标题。
	 */
	public native void setLineCaption(boolean caption);

	/**
	 * 获取直线标题偏移量。
	 */
	public native Point getLineCaptionOffset();

	/**
	 * 设置直线标题偏移量。
	 */
	public native void setLineCaptionOffset(Point offset);

	/**
	 * 检查是否有文件规范（附件）。
	 */
	public native boolean hasFilespec();

	/**
	 * 设置文件规范。
	 */
	public native void setFilespec(PDFObject fs);

	/**
	 * 获取文件规范。
	 */
	public native PDFObject getFilespec();

	public boolean hasFileSpecification() { return hasFilespec(); }
	public void setFileSpecification(PDFObject fs) { setFilespec(fs); }
	public PDFObject getFileSpecification() { return getFilespec(); }

	/**
	 * 检查是否有意图属性。
	 */
	public native boolean hasIntent();

	/**
	 * 获取注释意图。
	 */
	public native int getIntent();

	/**
	 * 设置注释意图。
	 */
	public native void setIntent(int intent);

	/** 鼠标移入事件 */
	public native void eventEnter();
	/** 鼠标移出事件 */
	public native void eventExit();
	/** 鼠标按下事件 */
	public native void eventDown();
	/** 鼠标抬起事件 */
	public native void eventUp();
	/** 获得焦点事件 */
	public native void eventFocus();
	/** 失去焦点事件 */
	public native void eventBlur();

	/**
	 * 更新注释的底层 PDF 对象。
	 * 在修改了注释属性（如内容、颜色、坐标）后，必须调用此函数以确保更改生效并更新外观。
	 * @return 成功返回 true。
	 */
	public native boolean update();

	/**
	 * 获取该注释对应的底层 PDF 对象。
	 */
	public native PDFObject getObject();

	/**
	 * 获取注释的语言设置。
	 */
	public native int getLanguage();

	/**
	 * 设置注释的语言。
	 */
	public native void setLanguage(int lang);

	/**
	 * 检查是否有对齐方式（Quadding）。
	 */
	public native boolean hasQuadding();

	/**
	 * 获取对齐方式（0=左对齐, 1=居中, 2=右对齐）。
	 */
	public native int getQuadding();

	/**
	 * 设置对齐方式。
	 */
	public native void setQuadding(int quadding);

	/**
	 * 获取默认外观（Default Appearance）字符串。
	 */
	public native DefaultAppearance getDefaultAppearance();

	/**
	 * 设置默认外观。
	 * @param font 字体名称。
	 * @param size 字体大小。
	 * @param color 颜色分量。
	 */
	public native void setDefaultAppearance(String font, float size, float[] color);

	protected native void setNativeAppearance(String appearance, String state, Matrix ctm, Rect bbox, PDFObject res, Buffer contents);
	protected native void setNativeAppearanceDisplayList(String appearance, String state, Matrix ctm, DisplayList list);
	protected native void setNativeAppearanceImage(Image image);

	/**
	 * 设置注释的外观流。
	 */
	public void setAppearance(String appearance, String state, Matrix ctm, Rect bbox, PDFObject res, Buffer contents) {
		setNativeAppearance(appearance, state, ctm, bbox, res, contents);
	}
	public void setAppearance(String appearance, Matrix ctm, Rect bbox, PDFObject res, Buffer contents) {
		setNativeAppearance(appearance, null, ctm, bbox, res, contents);
	}
	public void setAppearance(String appearance, Rect bbox, PDFObject res, Buffer contents) {
		setNativeAppearance(appearance, null, null, bbox, res, contents);
	}
	public void setAppearance(Matrix ctm, Rect bbox, PDFObject res, Buffer contents) {
		setNativeAppearance(null, null, ctm, bbox, res, contents);
	}
	public void setAppearance(Rect bbox, PDFObject res, Buffer contents) {
		setNativeAppearance(null, null, null, bbox, res, contents);
	}
	public void setAppearance(String appearance, String state, Matrix ctm, DisplayList list) {
		setNativeAppearanceDisplayList(appearance, state, ctm, list);
	}
	public void setAppearance(String appearance, Matrix ctm, DisplayList list) {
		setNativeAppearanceDisplayList(appearance, null, ctm, list);
	}
	public void setAppearance(String appearance, DisplayList list) {
		setNativeAppearanceDisplayList(appearance, null, null, list);
	}
	public void setAppearance(Matrix ctm, DisplayList list) {
		setNativeAppearanceDisplayList(null, null, ctm, list);
	}
	public void setAppearance(DisplayList list) {
		setNativeAppearanceDisplayList(null, null, null, list);
	}

	/**
	 * 使用图像作为注释的外观。
	 */
	public void setAppearance(Image image) {
		setNativeAppearanceImage(image);
	}

	/**
	 * 获取编辑时是否隐藏。
	 */
	public native boolean getHiddenForEditing();

	/**
	 * 设置编辑时是否隐藏。
	 */
	public native void setHiddenForEditing(boolean hidden);

	/**
	 * 应用修订。
	 * @param blackBoxes 是否绘制黑框。
	 */
	public boolean applyRedaction(boolean blackBoxes)
	{
		return applyRedaction(blackBoxes, PDFPage.REDACT_IMAGE_PIXELS, PDFPage.REDACT_LINE_ART_NONE, PDFPage.REDACT_TEXT_REMOVE);
	}

	/**
	 * 应用修订。
	 */
	public boolean applyRedaction(boolean blackBoxes, int imageMethod)
	{
		return applyRedaction(blackBoxes, imageMethod, PDFPage.REDACT_LINE_ART_NONE, PDFPage.REDACT_TEXT_REMOVE);
	}

	/**
	 * 应用修订。
	 */
	public boolean applyRedaction(boolean blackBoxes, int imageMethod, int lineArt)
	{
		return applyRedaction(blackBoxes, imageMethod, lineArt, PDFPage.REDACT_TEXT_REMOVE);
	}

	/**
	 * 应用修订（物理删除覆盖区域的内容）。
	 * @param blackBoxes 是否在删除区域留黑框。
	 * @param imageMethod 图片脱敏方法（见 PDFPage 常量）。
	 * @param lineArt 矢量图处理方式。
	 * @param text 文本处理方式。
	 * @return 成功返回 true。
	 */
	public native boolean applyRedaction(boolean blackBoxes, int imageMethod, int lineArt, int text);

	/** @deprecated use getBorderWidth instead. */
	public float getBorder() { return getBorderWidth(); }

	/** @deprecated use setBorderWidth instead. */
	public void setBorder(float width) { setBorderWidth(width); }
}
