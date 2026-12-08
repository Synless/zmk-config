
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/init.h>
#include <zephyr/sys/util.h>

#include <zmk/event_manager.h>
#include <zmk/hid_indicators.h>
#include <zmk/events/hid_indicators_changed.h>

static const struct gpio_dt_spec caps_led =
    GPIO_DT_SPEC_GET(DT_NODELABEL(caps_lock_led), gpios);

static const struct gpio_dt_spec scroll_led =
    GPIO_DT_SPEC_GET(DT_NODELABEL(scroll_lock_led), gpios);

static void update_indicators(zmk_hid_indicators_t indicators)
{
    gpio_pin_set_dt(&caps_led, (indicators & BIT(1)) != 0);
    gpio_pin_set_dt(&scroll_led, (indicators & BIT(2)) != 0);
}

static int tkl4_indicators_init(void)
{
    int ret;

    if (!gpio_is_ready_dt(&caps_led) ||
        !gpio_is_ready_dt(&scroll_led)) {
        return -ENODEV;
    }

    ret = gpio_pin_configure_dt(&caps_led, GPIO_OUTPUT_INACTIVE);
    if (ret < 0) {
        return ret;
    }

    ret = gpio_pin_configure_dt(&scroll_led, GPIO_OUTPUT_INACTIVE);
    if (ret < 0) {
        return ret;
    }

    update_indicators(zmk_hid_indicators_get_current_profile());

    return 0;
}

static int tkl4_indicators_listener(const zmk_event_t *eh)
{
    const struct zmk_hid_indicators_changed *event =
        as_zmk_hid_indicators_changed(eh);

    if (event) {
        update_indicators(event->indicators);
    }

    return ZMK_EV_EVENT_BUBBLE;
}

SYS_INIT(tkl4_indicators_init, APPLICATION, 90);

ZMK_LISTENER(tkl4_indicators, tkl4_indicators_listener);
ZMK_SUBSCRIPTION(tkl4_indicators, zmk_hid_indicators_changed);