// SPDX-License-Identifier: BSD-2-Clause-Patent
// Lite's Hekate-initialized PWM0. Do not initialize clocks, pinmux or panel power here.
#pragma once
#include <stdint.h>
namespace hoag_backlight {
constexpr uint32_t panel = 0x1020;
constexpr uint32_t pwm_enable = 1u << 31, duty_mask = 0x1ffu << 16;
constexpr uint32_t pwm_clock = 1u << 17;
constexpr uint32_t max_level = 2047, max_duty = 256;
constexpr uint32_t to_duty(uint32_t level)
{
    return ((level > max_level ? max_level : level) * max_duty + max_level / 2) / max_level;
}
constexpr uint32_t from_duty(uint32_t word)
{
    return (word & (1u << 24)) ? max_level : ((((word & duty_mask) >> 16) * max_level + max_duty / 2) / max_duty);
}
constexpr bool ready(uint32_t clk, uint32_t rst, uint32_t word)
{
    return (clk & pwm_clock) && !(rst & pwm_clock) && (word & pwm_enable);
}
constexpr uint32_t with_level(uint32_t word, uint32_t level)
{
    return (word & ~duty_mask) | (to_duty(level) << 16);
}
}
