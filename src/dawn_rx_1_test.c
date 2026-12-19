#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/conn.h>
#include <bluetooth/services/nus.h>
#include <zephyr/logging/log.h>
#include <zephyr/sys/atomic.h>
LOG_MODULE_REGISTER(dawn_rx_1_test);
static const struct gpio_dt_spec green = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);
static const struct gpio_dt_spec red = GPIO_DT_SPEC_GET(DT_ALIAS(led1), gpios);
static atomic_t linked;
static const struct bt_data ad[] = {
 BT_DATA_BYTES(BT_DATA_FLAGS, BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR),
 BT_DATA(BT_DATA_NAME_COMPLETE, CONFIG_BT_DEVICE_NAME, sizeof(CONFIG_BT_DEVICE_NAME)-1),
};
static const struct bt_data sd[] = { BT_DATA_BYTES(BT_DATA_UUID128_ALL, BT_UUID_NUS_VAL) };
static void connected(struct bt_conn *c, uint8_t err) { if (!err) atomic_set(&linked, 1); LOG_INF("Connection status %u", err); }
static void disconnected(struct bt_conn *c, uint8_t reason) { atomic_clear(&linked); LOG_INF("Disconnected %u", reason); }
BT_CONN_CB_DEFINE(callbacks) = { .connected=connected, .disconnected=disconnected };
static void received(struct bt_conn *c, const uint8_t *const data, uint16_t len) {
 int err = bt_nus_send(c, data, len);
 if (err) LOG_WRN("Echo failed %d", err);
}
static struct bt_nus_cb nus = { .received=received };
int main(void) {
 if (!gpio_is_ready_dt(&green) || !gpio_is_ready_dt(&red)) return 0;
 gpio_pin_configure_dt(&green, GPIO_OUTPUT_INACTIVE);
 gpio_pin_configure_dt(&red, GPIO_OUTPUT_INACTIVE);
 int err = bt_enable(NULL);
 if (!err) err = bt_nus_init(&nus);
 if (!err) err = bt_le_adv_start(BT_LE_ADV_PARAM(BT_LE_ADV_OPT_CONN, BT_GAP_ADV_FAST_INT_MIN_2, BT_GAP_ADV_FAST_INT_MAX_2, NULL), ad, ARRAY_SIZE(ad), sd, ARRAY_SIZE(sd));
 if (err) { LOG_ERR("BLE init %d", err); gpio_pin_set_dt(&red, 1); return 0; }
 while (1) {
  if (atomic_get(&linked)) gpio_pin_set_dt(&green, 1);
  else gpio_pin_toggle_dt(&green);
  k_sleep(K_MSEC(500));
 }
}
