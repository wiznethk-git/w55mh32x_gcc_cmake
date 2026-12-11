# Generated from the Keil project: ModuleDemo/WWDG/WWDG_Reset/USER/WWDG.uvprojx
# Sources live in the SDK submodule; this file only points at them.
set(D "${WIZ_SDK}/ModuleDemo/WWDG/WWDG_Reset")

add_executable(WWDG_Reset
    "${D}/USER/main.c"
    "${D}/USER/w55mh32_it.c"
    "${D}/USER/system_w55mh32.c"
    "${D}/SYSTEM/delay/delay.c"
)

target_include_directories(WWDG_Reset PRIVATE
    "${D}/SYSTEM/delay"
    "${D}/USER"
)

make_hex(WWDG_Reset)
