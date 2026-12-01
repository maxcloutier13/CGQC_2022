[] spawn {
    // Wait until Core is finished initializing.
    //waitUntil {sleep 1;cgqc_player_rank_found};
    // Version comes from script_version.hpp, baked into CfgPatches at pack time
    _version = getText (configFile >> "CfgPatches" >> "CGQC_2022" >> "versionStr");
    // Client-side code
    player setVariable ["cgqc_version_2023", _version, true]; // Set the client's mod version
};