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
// Use CBA XEH instead of "class EventHandlers { init = ...; }" inside our classes:
// a parentless EventHandlers block wipes the parent's handlers (incl. CBA_Extended_EventHandlers).
// Only for inits nobody else provides. CGQC core already adds, via config init:
//  - CGQC_fnc_addSpares on Car_F / Tank_F / Helicopter_Base_F (so the jeep gets it; the NDS 6x6
//    overrides that init with its own, hence the entry below),
//  - CGQC_fnc_loadMk3Menu on cgqc_box_mk2_parachute / _diving (core defines those boxes).
// Adding them here too would run them twice.
class Extended_Init_EventHandlers
{
    class cgqc_vic_quad_ext
    {
        class cgqc_2022_spares { init = "[_this select 0, 'car'] call CGQC_fnc_addSpares"; };
    };
    class cgqc_box_original
    {
        class cgqc_2022_arsenal { init = "_this execVM '\CGQC_2022\loadouts\cgqc_box_original.sqf'"; };
    };
};
