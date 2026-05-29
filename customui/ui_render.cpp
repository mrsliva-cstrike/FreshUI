//========= Copyright Valve Corporation, All rights reserved. ============//
#include "cbase.h"
#include "ui_render.h"
#include "ui_element.h"
#include <vgui/ISurface.h>
#include <vgui/ILocalize.h>
#include <vgui_controls/Controls.h>
#include "tier3/tier3.h"

// memdbgon must be the last include file in a .cpp file!!!
#include "tier0/memdbgon.h"

using namespace vgui;

struct UIFontEntry_t
{
	int m_iSize;
	HFont m_hFont;
};

static CUtlVector<UIFontEntry_t> g_UIFonts;

//-----------------------------------------------------------------------------
void UICustomRender::GetLocalizedText( const char *pszToken, wchar_t *pOut, int nOutBytesIn )
{
	if ( !pOut || nOutBytesIn < (int)sizeof( wchar_t ) )
		return;

	pOut[0] = 0;

	if ( pszToken && pszToken[0] == '#' && g_pVGuiLocalize )
	{
		const wchar_t *wsz = g_pVGuiLocalize->Find( pszToken );
		if ( wsz )
		{
			Q_wcsncpy( pOut, wsz, nOutBytesIn / sizeof( wchar_t ) );
			return;
		}
	}

	if ( g_pVGuiLocalize && pszToken )
	{
		g_pVGuiLocalize->ConvertANSIToUnicode( pszToken, pOut, nOutBytesIn );
	}
	else if ( pszToken )
	{
		V_UTF8ToUnicode( pszToken, pOut, nOutBytesIn );
	}
}

//-----------------------------------------------------------------------------
HFont UICustomRender::GetFontForSize( int pixelSize )
{
	for ( int i = 0; i < g_UIFonts.Count(); ++i )
	{
		if ( g_UIFonts[i].m_iSize == pixelSize )
			return g_UIFonts[i].m_hFont;
	}

	HFont hFont = surface()->CreateFont();
	surface()->SetFontGlyphSet( hFont, "Tahoma", pixelSize, 400, 0, 0, vgui::ISurface::FONTFLAG_ANTIALIAS );
	if ( hFont == INVALID_FONT )
	{
		hFont = surface()->CreateFont();
		surface()->SetFontGlyphSet( hFont, "Verdana", pixelSize, 400, 0, 0, vgui::ISurface::FONTFLAG_ANTIALIAS );
	}

	UIFontEntry_t entry;
	entry.m_iSize = pixelSize;
	entry.m_hFont = hFont;
	g_UIFonts.AddToTail( entry );
	return hFont;
}

//-----------------------------------------------------------------------------
static void DrawRoundedRect( int x, int y, int w, int h, int radius, Color col )
{
	if ( radius <= 0 || radius > MIN( w, h ) / 2 )
	{
		surface()->DrawSetColor( col );
		surface()->DrawFilledRect( x, y, x + w, y + h );
		return;
	}

	surface()->DrawSetColor( col );
	surface()->DrawFilledRect( x + radius, y, x + w - radius, y + h );
	surface()->DrawFilledRect( x, y + radius, x + radius, y + h - radius );
	surface()->DrawFilledRect( x + w - radius, y + radius, x + w, y + h - radius );
}

//-----------------------------------------------------------------------------
void UICustomRender::PaintElement( const CUIElement &element )
{
	if ( !element.ShouldDraw() )
		return;

	const CUIStyleState &style = element.GetStyle();
	int x = element.GetAbsX();
	int y = element.GetAbsY();
	int w = element.GetWidth();
	int h = element.GetHeight();

	if ( w <= 0 || h <= 0 )
		return;

	float opacity = style.m_bHasOpacity ? style.m_flOpacity : 1.0f;
	opacity = clamp( opacity, 0.0f, 1.0f );

	if ( style.m_bHasBgColor )
	{
		Color bg = style.m_bgColor;
		bg[3] = (int)( bg[3] * opacity );
		int radius = style.m_bHasBorderRadius ? (int)style.m_flBorderRadius : 0;
		DrawRoundedRect( x, y, w, h, radius, bg );
	}

	if ( element.GetText()[0] )
	{
		wchar_t wszText[256];
		GetLocalizedText( element.GetText(), wszText, sizeof( wszText ) );

		int fontSize = style.m_bHasFontSize ? style.m_iFontSize : 16;
		HFont hFont = GetFontForSize( fontSize );
		surface()->DrawSetTextFont( hFont );

		Color fg = style.m_bHasTextColor ? style.m_textColor : Color( 255, 255, 255, 255 );
		fg[3] = (int)( fg[3] * opacity );
		surface()->DrawSetTextColor( fg );

		int textW, textH;
		surface()->GetTextSize( hFont, wszText, textW, textH );

		int textX = x + 8;
		if ( style.m_bHasTextAlign && style.m_TextAlign == UI_ALIGN_CENTER )
		{
			textX = x + ( w - textW ) / 2;
		}
		else if ( style.m_bHasTextAlign && style.m_TextAlign == UI_ALIGN_RIGHT )
		{
			textX = x + w - textW - 8;
		}

		int textY = y + ( h - textH ) / 2;
		surface()->DrawSetTextPos( textX, textY );
		surface()->DrawPrintText( wszText, V_wcslen( wszText ) );
	}

	if ( element.IsHovered() && element.GetType() == UI_ELEMENT_BUTTON )
	{
		Color hoverOutline( 255, 255, 255, (int)( 80 * opacity ) );
		surface()->DrawSetColor( hoverOutline );
		surface()->DrawOutlinedRect( x, y, x + w, y + h );
	}
}

//-----------------------------------------------------------------------------
void UICustomRender::PaintTree( const CUIElement &root )
{
	if ( !root.ShouldDraw() )
		return;

	for ( int i = 0; i < root.GetChildCount(); ++i )
	{
		const CUIElement *pChild = root.GetChild( i );
		PaintTree( *pChild );
	}

	PaintElement( root );
}
