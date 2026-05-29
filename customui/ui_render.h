//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Maps CustomUI styles to VGUI surface draw calls.
//
//=============================================================================//

#ifndef UI_RENDER_H
#define UI_RENDER_H
#ifdef _WIN32
#pragma once
#endif

#include <vgui/VGUI.h>

class CUIElement;

//-----------------------------------------------------------------------------
namespace UICustomRender
{
	void GetLocalizedText( const char *pszToken, wchar_t *pOut, int nOutBytesIn );

	vgui::HFont GetFontForSize( int pixelSize );

	void PaintElement( const CUIElement &element );
	void PaintTree( const CUIElement &root );
}

#endif // UI_RENDER_H
