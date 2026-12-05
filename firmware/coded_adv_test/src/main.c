/* Adapted from Zephyr's samples/bluetooth/beacon (Apache-2.0, Copyright (c) 2015-2016 Intel Corporation).
 *
 * Test peer for BLEhound: a non-connectable extended advertiser whose *primary* advertising
 * channel PDUs go out on the LE Coded PHY. Zephyr's BT_LE_ADV_OPT_CODED puts both the primary and
 * the secondary advertising PHY on Coded; the payload fits a single PDU, so it leaves as
 * ADV_EXT_IND on 37/38/39 with no AuxPtr and no secondary-channel traffic — which is exactly the
 * case a 1M-only scanner cannot see.
 */

#include <zephyr/kernel.h>
#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/logging/log.h>
#include <zephyr/sys/printk.h>

LOG_MODULE_REGISTER(coded_adv, LOG_LEVEL_DBG);

#define DEVICE_NAME     CONFIG_BT_DEVICE_NAME
#define DEVICE_NAME_LEN (sizeof(DEVICE_NAME) - 1)

static const struct bt_data ad[] = {
	BT_DATA_BYTES(BT_DATA_FLAGS, BT_LE_AD_NO_BREDR),
	BT_DATA(BT_DATA_NAME_COMPLETE, DEVICE_NAME, DEVICE_NAME_LEN),
};

static const struct bt_le_adv_param adv_param = {
	.options = BT_LE_ADV_OPT_EXT_ADV | BT_LE_ADV_OPT_CODED,
	.interval_min = BT_GAP_ADV_SLOW_INT_MIN,
	.interval_max = BT_GAP_ADV_SLOW_INT_MAX,
};

static struct bt_le_ext_adv *adv_set;

static void bt_ready(int err)
{
	LOG_INF("Bluetooth enabled (err %d)", err);
	if (err) {
		return;
	}

	err = bt_le_ext_adv_create(&adv_param, NULL, &adv_set);
	LOG_INF("ext_adv_create -> %d", err);
	if (err) {
		return;
	}

	err = bt_le_ext_adv_set_data(adv_set, ad, ARRAY_SIZE(ad), NULL, 0);
	LOG_INF("ext_adv_set_data -> %d", err);
	if (err) {
		return;
	}

	err = bt_le_ext_adv_start(adv_set, BT_LE_EXT_ADV_START_DEFAULT);
	LOG_INF("ext_adv_start -> %d", err);
	if (err) {
		return;
	}

	printk("Coded-PHY advertiser running: LE Coded primary, non-connectable\n");
}

int main(void)
{
	int err;

	LOG_INF("coded_adv_test booting");
	err = bt_enable(bt_ready);
	LOG_INF("bt_enable returned %d", err);

	return 0;
}
