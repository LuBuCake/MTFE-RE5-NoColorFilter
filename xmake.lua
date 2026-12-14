set_xmakever("3.0.0")

includes("../CommonLibRE5")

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
        description = "Removes the green color filter from the stages",
    })
    set_symbols("debug")
    add_files("src/**.cpp")
