/*
 * $XTermId: StrToPmap.h,v 1.7 2026/12/23 22:20:28 tom Exp $
 */

/**************************************************************************
 * Copyright 2015-2022,2026 Thomas E. Dickey
 * Copyright 2002 Roland Krause
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, see <https://www.gnu.org/licenses/>.
 */

/*
 *
 * XawConvertStringToPixmap(), XawConvertStringToClipMask():
 *
 * Creates a depth-n Pixmap and its clip mask suitable for icons.
 * "string" represents a pixmap filename which may be absolute,
 * or relative to the global resource pixmapFilePath, class
 * PixmapFilePath.  If the resource is not defined, the default
 * value is the build symbol PIXMAPDIR.
 *
 * To use, include the following in your ClassInitialize procedure:
 *
 * static XtConvertArgRec screenConvertArg[] = {
 *  {XtWidgetBaseOffset, (XtPointer)XtOffsetOf(Widget, core.screen), sizeof(Screen *)},
 *  {XtWidgetBaseOffset, (XtPointer)XtOffsetOf(Widget, core.colormap), sizeof(Colormap)},
 * };
 *
 * XtAddConverter(XtRString, XtRPixmap, XawCvtStringToPixmap,
 *      screenConvertArg, XtNumber(screenConvertArg));
 *
 * Please don't use the new style installer XtSetTypeConverter()!
 * I used the old converter interface to avoid problems with editres.
 * Editres seems not to work correctly with new style converters.
 */
#ifndef _StrToPmap_h
#define _StrToPmap_h

#include <X11/Intrinsic.h>

void XawCvtStringToPixmap(
	XrmValuePtr,		/* Argument list for the converter	*/
	Cardinal *,		/* Number of arguments in the list	*/
	XrmValuePtr,		/* Resource to convert			*/
	XrmValuePtr		/* Conversion result			*/
);

void XawCvtStringToClipMask(
	XrmValuePtr,		/* Argument list for the converter	*/
	Cardinal *,		/* Number of arguments in the list	*/
	XrmValuePtr,		/* Resource to convert			*/
	XrmValuePtr		/* Conversion result			*/
);

Pixmap XawLocatePixmapFile(
	Screen *,		/* screen */
	Colormap,		/* colormap */
	char *,			/* PixmapName */
	char *,			/* srcname - RETURN */
	int,			/* srcnamelen */
	int *,			/* widthp - RETURN */
	int *,			/* heightp - RETURN */
	Pixmap *);		/* clipmask - RETURN */

#endif

