# Generated from the Keil project: ModuleDemo/WZTOE/22.MQTT&Aliyun/Project/Project.uvprojx
# Sources live in the SDK submodule; this file only points at them.
set(D "${WIZ_SDK}/ModuleDemo/WZTOE/22.MQTT&Aliyun")

add_executable(WZTOE_22_MQTT_Aliyun
    "${CMAKE_CURRENT_LIST_DIR}/main.c"   # local copy of the SDK main.c: edit network settings / IPs / ports here
    "${CMAKE_CURRENT_LIST_DIR}/MQTT/do_mqtt.c" # Override to change MQTT settings
    "${D}/USER/system_w55mh32.c"
    "${D}/USER/w55mh32_it.c"
    "${D}/USER/wiz_interface/wiz_interface.c"
    "${D}/USER/tim/bsp_tim.c"
    "${D}/USER/uart/bsp_uart.c"
    "${D}/USER/delay/delay.c"
    "${D}/USER/CJSON/cJSON.c"
    "${D}/USER/DNS/do_dns.c"
    "${D}/USER/rcc/bsp_rcc.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Ethernet/socket.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Ethernet/wizchip_conf.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/DHCP/dhcp.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/DNS/dns.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/MQTT/mqtt_interface.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/MQTT/MQTTClient.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/MQTT/MQTTPacket/src/MQTTConnectClient.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/MQTT/MQTTPacket/src/MQTTConnectServer.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/MQTT/MQTTPacket/src/MQTTDeserializePublish.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/MQTT/MQTTPacket/src/MQTTFormat.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/MQTT/MQTTPacket/src/MQTTPacket.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/MQTT/MQTTPacket/src/MQTTSerializePublish.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/MQTT/MQTTPacket/src/MQTTSubscribeClient.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/MQTT/MQTTPacket/src/MQTTSubscribeServer.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/MQTT/MQTTPacket/src/MQTTUnsubscribeClient.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/MQTT/MQTTPacket/src/MQTTUnsubscribeServer.c"
)

target_include_directories(WZTOE_22_MQTT_Aliyun PRIVATE
    "${D}/USER"
    "${WIZ_SDK}/Libraries/ioLibrary/Ethernet"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/DHCP"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/DNS"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/MQTT"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/MQTT/MQTTPacket/src"
    "${D}/USER/wiz_interface"
    "${D}/USER/tim"
    "${D}/USER/uart"
    "${D}/USER/CJSON"
    "${D}/USER/delay"
    "${D}/USER/DNS"
    "${CMAKE_CURRENT_LIST_DIR}/MQTT"
    "${D}/USER/rcc"
)

make_hex(WZTOE_22_MQTT_Aliyun)
