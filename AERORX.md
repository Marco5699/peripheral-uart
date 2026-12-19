# AeroRX R1 BLE test

Use the same NCS workspace and SDK revision as the receiver. Build from the workspace:

```sh
west build -p always -b aerorx_r1_uf2 peripheral-uart -- -DCONF_FILE=aerorx.conf -DDTC_OVERLAY_FILE=aerorx.overlay
```

Check build/zephyr/zephyr.uf2 and verify flash addresses against the installed bootloader before flashing. Scan for Dawn BLE Test in nRF Connect, connect, enable NUS TX notifications, then write to NUS RX to receive an echo. Green LED blinks while disconnected and stays on when connected; red indicates initialization failure. RTT logs only. No USB UART bridge or bonding in this test profile. Build and hardware behavior not yet verified.
