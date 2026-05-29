//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Example integration patterns for CustomUI with Source client VGUI.
//
// This file is reference-only documentation in code form; it is compiled so
// symbols stay available for copy/paste into mod-specific panels.
//
//=============================================================================//
#include "cbase.h"
#include "vgui_basepanel.h"
#include "customui_mainmenu.h"
#include "ui_manager.h"
#include "ienginevgui.h"

// memdbgon must be the last include file in a .cpp file!!!
#include "tier0/memdbgon.h"

/*
 * Pattern A — global bootstrap (already wired in vgui_int.cpp):
 *
 *   #include "customui/customui_mainmenu.h"
 *
 *   void VGui_CreateGlobalPanels( void )
 *   {
 *       ...
 *       CustomUIMainMenu_Init();
 *   }
 *
 *   void VGui_Shutdown()
 *   {
 *       CustomUIMainMenu_Shutdown();
 *       ...
 *   }
 *
 * Pattern B — embed inside a CBasePanel-derived HUD surface:
 *
 *   class CMyMenuHostPanel : public CBasePanel
 *   {
 *   public:
 *       CMyMenuHostPanel( vgui::Panel *parent ) : CBasePanel( parent, "MyMenuHost" )
 *       {
 *           SetPaintBackgroundEnabled( false );
 *           SetMouseInputEnabled( true );
 *       }
 *
 *       virtual void OnThink()
 *       {
 *           CBasePanel::OnThink();
 *           int w, h;
 *           vgui::surface()->GetScreenSize( w, h );
 *           SetBounds( 0, 0, w, h );
 *
 *           CUIManager *pUI = CustomUI_GetManager();
 *           if ( pUI && enginevgui->IsGameUIVisible() )
 *           {
 *               pUI->SetVisible( true );
 *               pUI->Update( w, h );
 *           }
 *       }
 *
 *       virtual void Paint()
 *       {
 *           CBasePanel::Paint();
 *           CUIManager *pUI = CustomUI_GetManager();
 *           if ( pUI && pUI->IsVisible() )
 *               pUI->Paint();
 *       }
 *
 *       virtual void OnCursorMoved( int x, int y )
 *       {
 *           CBasePanel::OnCursorMoved( x, y );
 *           CUIManager *pUI = CustomUI_GetManager();
 *           if ( pUI ) pUI->OnMouseMove( x, y );
 *       }
 *
 *       virtual void OnMousePressed( vgui::MouseCode code )
 *       {
 *           CBasePanel::OnMousePressed( code );
 *           CUIManager *pUI = CustomUI_GetManager();
 *           if ( pUI ) pUI->OnMousePressed( code );
 *       }
 *
 *       virtual void OnMouseReleased( vgui::MouseCode code )
 *       {
 *           CBasePanel::OnMouseReleased( code );
 *           CUIManager *pUI = CustomUI_GetManager();
 *           if ( pUI ) pUI->OnMouseReleased( code );
 *       }
 *   };
 *
 * Pattern C — IGameUI main menu override (GameUI011):
 *   gameui->SetMainMenuOverride( CustomUI_GetMenuPanel()->GetVPanel() );
 */

void CustomUI_LogIntegrationHints()
{
	if ( CustomUI_GetManager() )
	{
		DevMsg( "CustomUI: manager ready. Edit game/customui/main_menu.xml and main_menu.css\n" );
	}
}
