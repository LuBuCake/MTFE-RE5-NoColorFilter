set_xmakever("3.0.0")

-- CommonLibRE5: the lib/commonlibre5 submodule (git clone --recursive), or another copy with
-- xmake f --commonlibre5=<path> (to build against a CommonLibRE5 that is being changed at the same time).
option("commonlibre5")
    set_default("lib/commonlibre5")
    set_showmenu(true)
    set_description("Path to CommonLibRE5")
option_end()

includes(get_config("commonlibre5") or "lib/commonlibre5")

set_project("NoColorFilter")
set_version("1.0.0")
set_languages("c++23")
set_warnings("allextra")

add_rules("mode.debug", "mode.releasedbg")

target("NoColorFilter")
    add_rules("commonlibre5.plugin", {
        name = "NoColorFilter",
        author = "LuBuCake",
        title = "No Color Filter",
        description = "Removes the green color filter from the stages and cutscenes",
    })
    set_symbols("debug")
    add_files("src/**.cpp")
