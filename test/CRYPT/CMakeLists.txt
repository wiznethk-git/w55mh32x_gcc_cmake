set(D ${WIZ_SDK}/ModuleDemo/CRYPT/User)

# File list copied from the Keil project (Project.uvprojx);
# bignum_self_test.c and wiz_cephes.c are intentionally not built.
add_executable(CRYPT
    ${D}/main.c
    ${D}/w55mh32_it.c
    ${D}/system_w55mh32.c
    ${D}/cryptlibTest/aes_self_test.c
    ${D}/cryptlibTest/des_self_test.c
    ${D}/cryptlibTest/sha_self_test.c
    ${D}/cryptlibTest/sm1_self_test.c
    ${D}/cryptlibTest/sm3_self_test.c
    ${D}/cryptlibTest/sm4_self_test.c
    ${D}/cryptlibTest/sm7_self_test.c
    ${D}/cryptlibTest/debug.c
    ${D}/cryptlibTest/wiz_bignum_tool.c
)

target_include_directories(CRYPT PRIVATE
    ${D}                                            # w55mh32_conf.h, define.h
    ${D}/cryptlibTest                               # debug.h, wiz_bignum_tool.h
    ${WIZ_SDK}/Libraries/W55MH32Lib/inc/cryptlib    # wiz_crypt.h, wiz_aes.h, ...
)

# WIZnet crypto library (Keil-built, but standard ARM ELF → GNU ld can link it)
target_link_libraries(CRYPT PRIVATE
    ${WIZ_SDK}/Libraries/W55MH32Lib/lib/wiz_crypt.lib
)
target_link_options(CRYPT PRIVATE -Wl,--no-wchar-size-warning)

# main.c already defines _write() for GCC → don't add the Keil bridge
make_hex(CRYPT NO_KEIL_RETARGET)
