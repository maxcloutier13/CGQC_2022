// CGQC helicopters ----------------------------------------------------------------------------------
// Thin subclasses of the RHS helicopters: only what CGQC changes is listed here, everything else
// (flight model, turrets, HMDs from Kimi_HMDs_RHS, sounds, damage...) comes from RHS and follows its updates.
//
// Overriding a nested class needs the RHS class that DEFINES it re-declared with the SAME parents,
// otherwise the engine logs "Updating base class" and the RHS heli breaks. The declarations below
// mirror rhsusf_c_a2port_air / rhsgref_c_air exactly (checked against the RHS source on P:).

// Every RHS class in a chain is declared with its real parent (empty body = no change at runtime),
// so the binarizer (rapify) can resolve "class X : X" through the chain at pack time.

// --- RHS declarations ------------------------------------------------------------------------------
class RHS_UH60_Base : Heli_Transport_01_base_F {};
class RHS_UH60M_base : RHS_UH60_Base
{
    class Sounds : Sounds
    {
        class EngineExt;
    };
    class SoundsExt : SoundsExt
    {
        class Sounds : Sounds
        {
            class EngineExt;
            class DistanceSound;
        };
    };
};
class RHS_UH60M_US_base : RHS_UH60M_base {};
class RHS_UH60M : RHS_UH60M_US_base
{
    class Turrets : Turrets
    {
        class MainTurret;
        class RightDoorGun;
    };
};

class rhs_uh1h_base : Helicopter_Base_H
{
    class Sounds
    {
        class RotorLowOut;
        class RotorHighOut;
    };
    class SoundsExt
    {
        class Sounds
        {
            class Engine;
            class RotorLowOut;
            class RotorHighOut;
        };
    };
};
class rhs_uh1h_hidf : rhs_uh1h_base {};

class RHS_CH_47F_base : Heli_Transport_02_base_F
{
    class Sounds
    {
        class Engine;
        class RotorLowOut;
        class RotorHighOut;
    };
};
class RHS_CH_47F : RHS_CH_47F_base {};
class RHS_CH_47F_10 : RHS_CH_47F {};

class RHS_AH64_base : Heli_Attack_01_base_F
{
    class PilotCamera;
    class Components;
};
class RHS_AH64D : RHS_AH64_base
{
    class Turrets : Turrets
    {
        class MainTurret;
    };
    class Components : Components
    {
        class TransportPylonsComponent
        {
            class pylons
            {
                class pylonTip1;
                class pylon2;
                class pylon4;
            };
            class Presets;
        };
    };
    class UserActions
    {
        class IHADSS;
    };
};

// --- UH-60M Blackhawk --------------------------------------------------------------------------------
class cgqc_heli_uh60m : RHS_UH60M
{
    scope = 2;
    side = 1;
    author = "silent1";
    faction = "cgqc";
    displayName = "UH60M Blackhawk (12+3)";
    crew = "CGQC_units_mk2_Pilot_heli_ai";
    typicalCargo[] = {"CGQC_units_mk2_crew_heli_ai"};
    slingLoadMaxCargoMass = 12000;
    radarTargetSize = 0.5;
    // Kimi HMD on by default, 40% alpha (Kimi's own default is off / 20%)
    defaultUserMFDValues[] = {1, 0, 0, 0, 1, 0, 0.4};
    hiddenSelectionsTextures[] = {
        "cgqc_2022\vehicles\cgqc_heli_uh60_fuselage.paa",
        "cgqc_2022\vehicles\cgqc_heli_uh60_engine.paa",
        "rhsusf\addons\rhsusf_a2port_air\uh60m\data\default_co.paa",
        "rhsusf\addons\rhsusf_a2port_air\uh60m\data\uh60m_dust_filter_co.paa"};
    class Turrets : Turrets
    {
        class MainTurret : MainTurret
        {
            gunnerType = "CGQC_units_mk2_crew_heli_ai";
        };
        class RightDoorGun : RightDoorGun
        {
            gunnerType = "CGQC_units_mk2_crew_heli_ai";
        };
    };
    // Engine at half volume
    class Sounds : Sounds
    {
        class EngineExt : EngineExt
        {
            volume = "(camPos*((rotorSpeed-0.72)*4))/2";
        };
    };
    class SoundsExt : SoundsExt
    {
        class Sounds : Sounds
        {
            class EngineExt : EngineExt
            {
                volume = "(camPos*((rotorSpeed-0.72)*4))/2";
            };
            class DistanceSound : DistanceSound
            {
                volume = "(2 * camPos * (0 max (rotorSpeed-0.4)))/2";
            };
        };
    };
    #include "cgqc_heli_medium.sqf"
};

// --- UH-1H Huey ---------------------------------------------------------------------------------------
class cgqc_heli_uh1 : rhs_uh1h_hidf
{
    scope = 2;
    scopeCurator = 2;
    side = 1;
    author = "silent1";
    faction = "cgqc";
    displayName = "UH1H Huey(8+3)";
    crew = "CGQC_units_mk2_Pilot_heli_ai";
    typicalCargo[] = {"CGQC_units_mk2_crew_heli_ai"};
    slingLoadMaxCargoMass = 4000;
    radarTargetSize = 0.5;
    lockDetectionSystem = 12;
    incomingMissileDetectionSystem = 26;
    hiddenSelectionsTextures[] = {
        "cgqc_2022\vehicles\cgqc_heli_uh-1_exterior.paa",
        "cgqc_2022\vehicles\cgqc_heli_uh-1_interior.paa",
        "rhsgref\addons\rhsgref_air\uh1h\data\mlod_hidf_grey_co.paa",
        ""};
    // Rotor/engine at half volume
    class Sounds : Sounds
    {
        class RotorLowOut : RotorLowOut
        {
            volume = "(camPos*(0 max (rotorSpeed-0.1)))/2";
        };
        class RotorHighOut : RotorHighOut
        {
            volume = "(camPos*10*(0 max (rotorThrust-0.9)))/2";
        };
    };
    class SoundsExt : SoundsExt
    {
        class Sounds : Sounds
        {
            class Engine : Engine
            {
                volume = "(camPos*((rotorSpeed-0.72)*4))/2";
            };
            class RotorLowOut : RotorLowOut
            {
                volume = "(camPos*(0 max (rotorSpeed-0.1)))/2";
            };
            class RotorHighOut : RotorHighOut
            {
                volume = "(camPos*10*(0 max (rotorThrust-0.9)))/2";
            };
        };
    };
    #include "cgqc_heli_medium.sqf"
};

// --- CH-47F Chinook -----------------------------------------------------------------------------------
class cgqc_heli_ch47_10 : RHS_CH_47F_10
{
    scope = 2;
    side = 1;
    author = "silent1";
    faction = "cgqc";
    displayName = "CH47f Chinook (24+3)";
    crew = "CGQC_units_mk2_Pilot_heli_ai";
    typicalCargo[] = {"CGQC_units_mk2_crew_heli_ai"};
    slingLoadMaxCargoMass = 20000;
    radarTargetSize = 1;
    // Rotor/engine at half volume
    class Sounds : Sounds
    {
        class Engine : Engine
        {
            volume = "(camPos*((rotorSpeed-0.72)*4))/2";
        };
        class RotorLowOut : RotorLowOut
        {
            volume = "(camPos*(0 max (rotorSpeed-0.1)))/2";
        };
        class RotorHighOut : RotorHighOut
        {
            volume = "(camPos*10*(0 max (rotorThrust-0.95)))/2";
        };
    };
    #include "cgqc_heli_heavy.sqf"
};

// --- AH-64D Apache ------------------------------------------------------------------------------------
class cgqc_heli_AH64D : RHS_AH64D
{
    scope = 2;
    side = 1;
    author = "silent1";
    faction = "cgqc";
    displayName = "AH-64D Apache (2)";
    crew = "CGQC_units_mk2_Pilot_heli_ai";
    radarTargetSize = 0.7;
    fuelCapacity = 2500;
    // + AI laser designator
    weapons[] = {"rhs_weap_mastersafe", "rhs_weap_laserDesignator_AI", "rhsusf_weap_ANALQ144"};
    magazines[] = {"rhsusf_mag_DIRCM", "rhsusf_mag_DIRCM", "rhsusf_mag_DIRCM", "rhsusf_mag_DIRCM", "rhsusf_mag_DIRCM",
                   "rhsusf_mag_DIRCM", "rhsusf_mag_DIRCM", "rhsusf_mag_DIRCM", "rhsusf_mag_DIRCM", "rhsusf_mag_DIRCM",
                   "rhs_laserfcsmag", "rhs_LaserMag_ai"};
    hiddenSelectionsTextures[] = {
        "cgqc_2022\vehicles\cgqc_heli_ah64.paa",
        "cgqc_2022\vehicles\cgqc_heli_ah64_details.paa",
        "",
        "#(argb,8,8,3)color(0,0,0,1.0,co)",
        "#(argb,8,8,3)color(0,0,0,1.0,co)",
        "#(argb,8,8,3)color(0,0,0,1.0,co)",
        "#(argb,8,8,3)color(0,0,0,1.0,co)"};
    // Pilot PNVS: one zoomable mode instead of RHS's fixed W/M/N steps
    class PilotCamera : PilotCamera
    {
        class OpticsIn
        {
            class Wide
            {
                hitpoint = "Hit_Optic_PNVS";
                camPos = "gunnerView";
                camDir = "gunnerview_dir";
                opticsDisplayName = "W";
                initAngleX = 0;
                minAngleX = -30;
                maxAngleX = 30;
                initAngleY = 0;
                minAngleY = -100;
                maxAngleY = 100;
                initFov = 0.456;
                minFov = 0.021875;
                maxFov = 1.2;
                visionMode[] = {"Ti"};
                thermalMode[] = {0, 1};
                gunnerOpticsModel = "\rhsusf\addons\rhsusf_a2port_air\ah64\gunnerOptics_ah64";
            };
        };
    };
    // Gunner TADS: wide + one zoomable stabilized mode (no fixed narrow step)
    class Turrets : Turrets
    {
        class MainTurret : MainTurret
        {
            class OpticsIn
            {
                class Wide
                {
                    hitpoint = "Hit_Optic_TADS";
                    opticsDisplayName = "W";
                    initAngleX = 0;
                    minAngleX = -30;
                    maxAngleX = 30;
                    initAngleY = 0;
                    minAngleY = -100;
                    maxAngleY = 100;
                    initFov = 0.456;
                    minFov = 0.456;
                    maxFov = 0.456;
                    directionStabilized = 0;
                    visionMode[] = {"Normal", "Ti"};
                    thermalMode[] = {0, 1};
                    gunnerOpticsModel = "\rhsusf\addons\rhsusf_a2port_air\ah64\gunnerOptics_ah64";
                };
                class Medium : Wide
                {
                    directionStabilized = 1;
                    opticsDisplayName = "M - Stabilized";
                    initFov = 0.456;
                    minFov = 0.021875;
                    maxFov = 1.2;
                    gunnerOpticsModel = "\rhsusf\addons\rhsusf_a2port_air\ah64\gunnerOptics_ah64_2";
                };
            };
        };
    };
    // Default pylons + "Spécial Audi" preset
    class Components : Components
    {
        class TransportPylonsComponent : TransportPylonsComponent
        {
            class pylons : pylons
            {
                class pylonTip1 : pylonTip1
                {
                    attachment = "rhs_mag_ATAS_AH64_2";
                };
                class pylon2 : pylon2
                {
                    attachment = "rhs_mag_M229_19";
                };
                class pylon4 : pylon4
                {
                    attachment = "rhs_mag_AGM114L_4";
                };
            };
            class Presets : Presets
            {
                class audi
                {
                    displayName = "Spécial Audi";
                    attachment[] = {"rhs_mag_ATAS_AH64_2", "rhs_mag_M229_19", "rhs_mag_AGM114L_4", "rhs_mag_AGM114L_4",
                                    "rhs_mag_M229_19", "rhs_mag_ATAS_AH64_2", "rhsusf_M130_CMFlare_Chaff_Magazine_x2"};
                };
            };
        };
    };
    // IHADSS toggle without needing the rhsusf_ihadss helmet
    class UserActions : UserActions
    {
        class IHADSS : IHADSS
        {
            condition = "((call rhsusf_fnc_findPlayer) in this)";
        };
    };
    class TransportMagazines {};
    class TransportItems
    {
        class _xx_ACE_fieldDressing
        {
            count = 10;
            name = "ACE_fieldDressing";
        };
    };
    class TransportWeapons {};
    class TransportBackpacks {};
};
class cgqc_heli_AH64D_dickforce : cgqc_heli_AH64D
{
    displayName = "AH-64D Apache Dickforce";
    editorSubcategory = "EdSubcat_cgqc_funstuff";
    hiddenSelectionsTextures[] = {
        "cgqc_2022\vehicles\cgqc_heli_ah64_dickforce.paa",
        "cgqc_2022\vehicles\cgqc_heli_ah64_details.paa",
        "",
        "#(argb,8,8,3)color(0,0,0,1.0,co)",
        "#(argb,8,8,3)color(0,0,0,1.0,co)",
        "#(argb,8,8,3)color(0,0,0,1.0,co)",
        "#(argb,8,8,3)color(0,0,0,1.0,co)"};
};
