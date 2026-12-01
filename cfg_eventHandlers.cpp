class Extended_PreInit_EventHandlers
{
    class CGQC_2022
    {
        // This will be executed once in 3DEN, main menu and before briefing has started for every mission
        // init = QUOTE(call COMPILE_FILE(XEH_preInit));
        // Load the arsenal categories
        init = "execVM '\cgqc_2022\factions\pre_init_player.sqf'";
    };
};

class Extended_PostInit_EventHandlers
{
    class CGQC_2022
    {
        // This will be executed once for each mission, once the mission has started       
        // init = QUOTE(call COMPILE_FILE(XEH_postInit));
        // Custom init
        //init = "execVM '\cgqc_2022\factions\init_player.sqf';";
        init = "execVM '\cgqc_2022\factions\init_player.sqf'";
    };
};

class Extended_PreStart_EventHandlers
{
    class CGQC_2022
    {
        // This will be executed once before entering the main menu.
        // init = QUOTE(call COMPILE_FILE(XEH_preStart));
    };
};

// Per-class init handlers -----------------------------------------------------------------
// Use CBA XEH instead of "class EventHandlers { init = ...; }" inside the vehicle classes:
// a parentless EventHandlers block wipes the parent's handlers (incl. CBA_Extended_EventHandlers).
// Subclasses inherit these entries (e.g. cgqc_vic_jeep_cov / _hmg get the jeep spares).
class Extended_Init_EventHandlers
{
    class cgqc_vic_quad_ext
    {
        class cgqc_2022_spares { init = "[_this select 0, 'car'] call CGQC_fnc_addSpares"; };
    };
    class cgqc_vic_jeep
    {
        class cgqc_2022_spares { init = "[_this select 0, 'car'] call CGQC_fnc_addSpares"; };
    };
    class cgqc_box_original
    {
        class cgqc_2022_arsenal { init = "_this execVM '\CGQC_2022\loadouts\cgqc_box_original.sqf'"; };
    };
    class cgqc_box_mk2_parachute
    {
        class cgqc_2022_menu { init = "[_this, 'para'] call CGQC_fnc_loadMk3Menu"; };
    };
    class cgqc_box_mk2_diving
    {
        class cgqc_2022_menu { init = "[_this, 'dive'] call CGQC_fnc_loadMk3Menu"; };
    };
};
