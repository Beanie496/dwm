/* See LICENSE file for copyright and license details. */
#include <X11/XF86keysym.h>

/* appearance */
static const unsigned int borderpx  = 3;        /* border pixel of windows */
static const unsigned int gappx     = 8;        /* gaps between windows */
static const unsigned int snap      = 32;       /* snap pixel */
static const int cornerradius       = 3;        /* corner radius of windows */
static const int showbar            = 1;        /* 0 means no bar */
static const int topbar             = 1;        /* 0 means bottom bar */
static const int vertpad            = 8;        /* vertical padding of bar */
static const int sidepad            = 8;        /* horizontal padding of bar */
static const char *fonts[]          = { "LiberationMono:size=8", "Noto Color Emoji:size=8" };
static const char dmenufont[]       = "LiberationMono:size=8";
static const char col_black[]       = "#000000";
static const char col_gray1[]       = "#222222";
static const char col_gray2[]       = "#444444";
static const char col_gray3[]       = "#bbbbbb";
static const char col_gray4[]       = "#eeeeee";
static const char col_lavender[]    = "#ccbfd9";
static const char col_purple[]      = "#271737";
static const char col_borderbar[]   = "#ccbfd9";
static const char *colors[][3]      = {
	/*               fg            bg            border   */
	[SchemeNorm] = { col_lavender, col_purple,   col_purple },
	[SchemeSel]  = { col_purple,   col_lavender, col_lavender },
};

/* tagging */
static const char *tags[] = { "1", "2", "3", "4", "5", "6", "7", "8", "9" };

static const Rule rules[] = {
	/* xprop(1):
	 *	WM_CLASS(STRING) = instance, class
	 *	WM_NAME(STRING) = title
	 */
	/* class         instance  title  command        tags mask  isfloating  monitor  borderpx */
	{ "tf_linux64",  NULL,     NULL,  NULL,          0,         False,      -1,      0 },
	{ "obsidian",    NULL,     NULL,  "obsidian",    1 << 0,    False,      -1,      -1 },
	{ "qBittorrent", NULL,     NULL,  "qbittorrent", 1 << 6,    False,      -1,      -1 },
	{ "thunderbird", NULL,     NULL,  "thunderbird", 1 << 7,    False,      -1,      -1 },
	{ "Spotify",     NULL,     NULL,  "spotify",     1 << 8,    False,      -1,      -1 },
};

/* layout(s) */
static const float mfact     = 65.0 / 128.0; /* factor of master area size [0.05..0.95] */
static const int nmaster     = 1;    /* number of clients in master area */
static const int resizehints = 1;    /* 1 means respect size hints in tiled resizals */
static const int lockfullscreen = 1; /* 1 will force focus on the fullscreen window */
static const int refreshrate = 120;  /* refresh rate (per second) for client move/resize */

static const Layout layouts[] = {
	/* symbol     arrange function */
	{ "[]=",      tile },    /* first entry is default */
	{ "><>",      NULL },    /* no layout function means floating behavior */
	{ "[M]",      monocle },
};

/* key definitions */
#define MODKEY Mod1Mask
#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                       KEY,      view,           {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask,           KEY,      toggleview,     {.ui = 1 << TAG} }, \
	{ MODKEY|ShiftMask,             KEY,      tag,            {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask|ShiftMask, KEY,      toggletag,      {.ui = 1 << TAG} },

/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

/* commands */
static char dmenumon[2] = "0"; /* component of dmenucmd, manipulated in spawn() */
static const char *dmenucmd[] = { "dmenu_run", "-m", dmenumon, "-fn", dmenufont, "-nb", col_purple, "-nf", col_lavender, "-sb", col_lavender, "-sf", col_purple, NULL };
static const char *termcmd[]  = { "st", NULL };

static const Key keys[] = {
	/* modifier               key                        function         argument */
	{      0,                 XF86XK_AudioMute,          spawn,           SHCMD("wpctl set-mute @DEFAULT_SINK@ toggle; kill -36 $(pidof dwmblocks)") },
	{ ControlMask,            XF86XK_AudioMute,          spawn,           SHCMD("wpctl set-mute @DEFAULT_SOURCE@ toggle; kill -35 $(pidof dwmblocks)") },
	{      0,                 XF86XK_AudioLowerVolume,   spawn,           SHCMD("wpctl set-volume @DEFAULT_SINK@ 5%-; kill -36 $(pidof dwmblocks)") },
	{ ShiftMask,              XF86XK_AudioLowerVolume,   spawn,           SHCMD("wpctl set-volume @DEFAULT_SINK@ 1%-; kill -36 $(pidof dwmblocks)") },
	{ ControlMask,            XF86XK_AudioLowerVolume,   spawn,           SHCMD("wpctl set-volume @DEFAULT_SOURCE@ 5%-; kill -35 $(pidof dwmblocks)") },
	{ ControlMask|ShiftMask,  XF86XK_AudioLowerVolume,   spawn,           SHCMD("wpctl set-volume @DEFAULT_SOURCE@ 1%-; kill -35 $(pidof dwmblocks)") },
	{      0,                 XF86XK_AudioRaiseVolume,   spawn,           SHCMD("wpctl set-volume @DEFAULT_SINK@ 5%+; kill -36 $(pidof dwmblocks)") },
	{ ShiftMask,              XF86XK_AudioRaiseVolume,   spawn,           SHCMD("wpctl set-volume @DEFAULT_SINK@ 1%+; kill -36 $(pidof dwmblocks)") },
	{ ControlMask,            XF86XK_AudioRaiseVolume,   spawn,           SHCMD("wpctl set-volume @DEFAULT_SOURCE@ 5%+; kill -35 $(pidof dwmblocks)") },
	{ ControlMask|ShiftMask,  XF86XK_AudioRaiseVolume,   spawn,           SHCMD("wpctl set-volume @DEFAULT_SOURCE@ 1%+; kill -35 $(pidof dwmblocks)") },
	{      0,                 XF86XK_MonBrightnessDown,  spawn,           SHCMD("$HOME/coding/scripts/dwm_brightness 5%-") },
	{ ShiftMask,              XF86XK_MonBrightnessDown,  spawn,           SHCMD("$HOME/coding/scripts/dwm_brightness 1%-") },
	{      0,                 XF86XK_MonBrightnessUp,    spawn,           SHCMD("$HOME/coding/scripts/dwm_brightness 5%+") },
	{ ShiftMask,              XF86XK_MonBrightnessUp,    spawn,           SHCMD("$HOME/coding/scripts/dwm_brightness 1%+") },
	{      0,                 XK_Print,                  spawn,           SHCMD("flameshot full") },
	{ ControlMask,            XK_Print,                  spawn,           SHCMD("flameshot gui") },
	{ MODKEY,                 XK_0,                      view,            {.ui = ~0 } },
	{ MODKEY,                 XK_minus,                  setgaps,         {.i = -1 } },
	{ MODKEY,                 XK_equal,                  setgaps,         {.i = +1 } },
	{ MODKEY|ShiftMask,       XK_equal,                  setgaps,         {.i = 0  } },
	{ MODKEY,                 XK_Tab,                    view,            {0} },
	{ MODKEY,                 XK_q,                      spawn,           SHCMD("qbittorrent") },
	{ MODKEY|ShiftMask,       XK_q,                      quit,            {0} },
	{ MODKEY,                 XK_t,                      setlayout,       {.v = &layouts[0]} },
	{ MODKEY|ShiftMask,       XK_t,                      spawn,           SHCMD("thunderbird") },
	{ MODKEY,                 XK_i,                      incnmaster,      {.i = +1 } },
	{ MODKEY,                 XK_o,                      spawn,           SHCMD("obsidian") },
	{ MODKEY|ShiftMask,       XK_o,                      spawn,           SHCMD("libreoffice") },
	{ MODKEY|ControlMask,     XK_o,                      spawn,           SHCMD("obs") },
	{ MODKEY,                 XK_p,                      spawn,           {.v = dmenucmd } },
	{ MODKEY|ShiftMask,       XK_p,                      spawn,           SHCMD("$BROWSER") },
	{ MODKEY|ControlMask,     XK_p,                      spawn,           SHCMD("prismlauncher") },
	{ MODKEY,                 XK_Return,                 spawn,           {.v = termcmd } },
	{ MODKEY|ShiftMask,       XK_Return,                 zoom,            {0} },
	{ MODKEY,                 XK_a,                      spawn,           SHCMD("audacity") },
	{ MODKEY,                 XK_s,                      spawn,           SHCMD("spotify") },
	{ MODKEY|ShiftMask,       XK_s,                      spawn,           SHCMD("steam") },
	{ MODKEY,                 XK_d,                      incnmaster,      {.i = -1 } },
	{ MODKEY,                 XK_f,                      setlayout,       {.v = &layouts[1]} },
	{ MODKEY|ShiftMask,       XK_f,                      togglefullscr,   {0} },
	{ MODKEY,                 XK_g,                      spawn,           SHCMD("gimp") },
	{ MODKEY,                 XK_h,                      setmfact,        {.f = -(1.0 / 64)} },
	{ MODKEY|ShiftMask,       XK_h,                      setmfact,        {.f = -(1.0 / 128)} },
	{ MODKEY,                 XK_j,                      focusstack,      {.i = +1 } },
	{ MODKEY,                 XK_k,                      focusstack,      {.i = -1 } },
	{ MODKEY,                 XK_l,                      setmfact,        {.f = +(1.0 / 64)} },
	{ MODKEY|ShiftMask,       XK_l,                      setmfact,        {.f = +(1.0 / 128)} },
	{ MODKEY,                 XK_z,                      spawn,           SHCMD("zathura") },
	{ MODKEY|ShiftMask,       XK_c,                      killclient,      {0} },
	{ MODKEY,                 XK_b,                      togglebar,       {0} },
	{ MODKEY,                 XK_n,                      spawn,           SHCMD("nerd-dictation soft") },
	{ MODKEY|ShiftMask,       XK_n,                      spawn,           SHCMD("nerd-dictation hard") },
	{ MODKEY,                 XK_m,                      setlayout,       {.v = &layouts[2]} },
	{ MODKEY,                 XK_comma,                  focusmon,        {.i = -1 } },
	{ MODKEY|ShiftMask,       XK_comma,                  tagmon,          {.i = -1 } },
	{ MODKEY,                 XK_period,                 focusmon,        {.i = +1 } },
	{ MODKEY|ShiftMask,       XK_period,                 tagmon,          {.i = +1 } },
	{ MODKEY,                 XK_space,                  setlayout,       {0} },
	{ MODKEY|ShiftMask,       XK_space,                  togglefloating,  {0} },
	TAGKEYS(                  XK_1,                                        0)
	TAGKEYS(                  XK_2,                                        1)
	TAGKEYS(                  XK_3,                                        2)
	TAGKEYS(                  XK_4,                                        3)
	TAGKEYS(                  XK_5,                                        4)
	TAGKEYS(                  XK_6,                                        5)
	TAGKEYS(                  XK_7,                                        6)
	TAGKEYS(                  XK_8,                                        7)
	TAGKEYS(                  XK_9,                                        8)
};

/* button definitions */
/* click can be ClkTagBar, ClkLtSymbol, ClkStatusText, ClkWinTitle, ClkClientWin, or ClkRootWin */
static const Button buttons[] = {
	/* click                event mask      button          function        argument */
	{ ClkLtSymbol,          0,              Button1,        setlayout,      {0} },
	{ ClkLtSymbol,          0,              Button3,        setlayout,      {.v = &layouts[2]} },
	{ ClkWinTitle,          0,              Button2,        zoom,           {0} },
	{ ClkStatusText,        0,              Button2,        spawn,          {.v = termcmd } },
	{ ClkClientWin,         MODKEY,         Button1,        movemouse,      {0} },
	{ ClkClientWin,         MODKEY,         Button2,        togglefloating, {0} },
	{ ClkClientWin,         MODKEY,         Button3,        resizemouse,    {0} },
	{ ClkTagBar,            0,              Button1,        view,           {0} },
	{ ClkTagBar,            0,              Button3,        toggleview,     {0} },
	{ ClkTagBar,            MODKEY,         Button1,        tag,            {0} },
	{ ClkTagBar,            MODKEY,         Button3,        toggletag,      {0} },
};
