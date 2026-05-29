//========= Copyright Valve Corporation, All rights reserved. ============//
#include "cbase.h"
#include "customui_mainmenu.h"
#include "ui_vgui_panel.h"
#include "ui_shell.h"
#include "ui_manager.h"
#include "ienginevgui.h"
#include <vgui/IVGui.h>
#include <vgui_controls/Controls.h>

// memdbgon must be the last include file in a .cpp file!!!
#include "tier0/memdbgon.h"

//-----------------------------------------------------------------------------
static vgui::VPANEL CustomUI_GetHostParentPanel()
{
	if ( !enginevgui )
		return NULL;

	vgui::VPANEL root = enginevgui->GetPanel( PANEL_ROOT );
	if ( root )
		return root;

	return enginevgui->GetPanel( PANEL_CLIENTDLL );
}

static CUICustomUIShell *g_pCustomUIShell = NULL;
static CUIMenuVGuiPanel *g_pCustomUIMenuPanel = NULL;

ConVar customui_mainmenu( "customui_mainmenu", "1", FCVAR_ARCHIVE, "Use XML/CSS CustomUI when GameUI is visible." );

//-----------------------------------------------------------------------------
void CustomUIMainMenu_Init()
{
	if ( g_pCustomUIShell || !customui_mainmenu.GetBool() )
		return;

	g_pCustomUIShell = new CUICustomUIShell();
	if ( !g_pCustomUIShell->Init() )
	{
		delete g_pCustomUIShell;
		g_pCustomUIShell = NULL;
		Warning( "CustomUI: failed to initialize. Place customui/*.xml and *.css in your mod folder.\n" );
		return;
	}

	vgui::VPANEL parent = CustomUI_GetHostParentPanel();
	g_pCustomUIMenuPanel = new CUIMenuVGuiPanel( parent, g_pCustomUIShell );

	DevMsg( "CustomUI shell initialized (main / new game / settings / console).\n" );
}

//-----------------------------------------------------------------------------
void CustomUIMainMenu_Shutdown()
{
	if ( g_pCustomUIMenuPanel )
	{
		g_pCustomUIMenuPanel->MarkForDeletion();
		g_pCustomUIMenuPanel = NULL;
	}

	delete g_pCustomUIShell;
	g_pCustomUIShell = NULL;
}

//-----------------------------------------------------------------------------
CUIManager *CustomUI_GetManager()
{
	if ( !g_pCustomUIShell )
		return NULL;
	return g_pCustomUIShell->GetActiveManager();
}

//-----------------------------------------------------------------------------
CUIMenuVGuiPanel *CustomUI_GetMenuPanel()
{
	return g_pCustomUIMenuPanel;
}

//-----------------------------------------------------------------------------
void CustomUIMainMenu_SetEnabled( bool bEnabled )
{
	customui_mainmenu.SetValue( bEnabled ? 1 : 0 );
	if ( bEnabled && !g_pCustomUIShell )
	{
		CustomUIMainMenu_Init();
	}
	else if ( !bEnabled && g_pCustomUIShell )
	{
		CustomUIMainMenu_Shutdown();
	}
}

//-----------------------------------------------------------------------------
bool CustomUIMainMenu_IsEnabled()
{
	return customui_mainmenu.GetBool() && g_pCustomUIShell != NULL;
}

//-----------------------------------------------------------------------------
void CustomUIMainMenu_PostRender()
{
	if ( !g_pCustomUIShell || !g_pCustomUIMenuPanel )
		return;

	if ( !g_pCustomUIMenuPanel->IsVisible() )
		return;

	if ( engine && engine->Con_IsVisible() )
		return;

	g_pCustomUIShell->Paint();
}
