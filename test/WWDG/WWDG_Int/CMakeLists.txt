# Generated from the Keil project: ModuleDemo/WWDG/WWDG_Int/USER/WWDG.uvprojx
# Sources live in the SDK submodule; this file only points at them.
set(D "${WIZ_SDK}/ModuleDemo/WWDG/WWDG_Int")

add_executable(WWDG_Int
    "${D}/USER/main.c"
    "${D}/USER/w55mh32_it.c"
    "${D}/USER/system_w55mh32.c"
    "${D}/SYSTEM/delay/delay.c"
)

target_include_directories(WWDG_Int PRIVATE
    "${D}/SYSTEM/delay"
    "${D}/USER"
)

make_hex(WWDG_Int)
