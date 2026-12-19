# Dawn RX 1 BLE test

Use the same NCS workspace and SDK revision as the receiver. Build from the workspace:

```sh
west build -p always -b dawn_rx_1_uf2 peripheral-uart -- -DCONF_FILE=dawn_rx_1.conf -DDTC_OVERLAY_FILE=dawn_rx_1.overlay
```

Check build/zephyr/zephyr.uf2 and verify flash addresses against the installed bootloader before flashing. Scan for Dawn RX 1 in nRF Connect, connect, enable NUS TX notifications, then write to NUS RX to receive an echo. Green LED blinks while disconnected and stays on when connected; red indicates initialization failure. RTT logs only. No USB UART bridge or bonding in this test profile. Build and hardware behavior not yet verified.
