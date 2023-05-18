/**
*********************************************************************************************************
*               Copyright(c) 2015, Realtek Semiconductor Corporation. All rights reserved.
**********************************************************************************************************
* @file     mp_test.h
* @brief    .
* @details
* @author   ranhui_xia
* @date     2020-05-14
* @version  v1.1
*********************************************************************************************************
*/

#ifndef _MP_CONFIG_H
#define _MP_CONFIG_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stdbool.h"
#include "stdint.h"
#include "key_handle.h"

/*============================================================================*
 *                              Macros
 *============================================================================*/
#define FP_MAX_LINE_NUM 5
#define FP_MAC_ADDR_LEN 6
#define FP_LINK_KEY_LEN 16
#define FP_CCCD_BITS_CNT 36
#define FP_CCCD_DATA_LEN 32

#define MP_TEST_MODE_FLG_ENABLE_VALUE       0x74657374
#define MP_TEST_MODE_FLG_DISABLE_VALUE      0x50245150

void mp_test_init_data(void);
bool mp_test_enable_test_mode_flag(void);
bool mp_test_disable_test_mode_flag(void);
bool mp_test_is_test_mode_flag_en(void);
bool mp_test_set_fast_pair_info(uint8_t index);
bool mp_test_clear_bond_info(void);
bool mp_test_handle_comb_keys_timer_cb(uint32_t combine_status);
#if (MP_TEST_MODE_TRIG_SEL & MP_TEST_MODE_TRIG_BY_GPIO)
void mp_test_check_trig_gpio_status(void);
#endif
bool mp_test_load_fp_mac_addr(void);

#ifdef __cplusplus
}
#endif

#endif /* _PROFILE_INIT_H */
