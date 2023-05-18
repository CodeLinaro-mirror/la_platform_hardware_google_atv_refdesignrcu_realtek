/**
*********************************************************************************************************
*               Copyright(c) 2017, Realtek Semiconductor Corporation. All rights reserved.
**********************************************************************************************************
* @file     ir_service.c
* @brief    IR service source file.
* @details  Interfaces to access IR service.
* @author
* @date
* @version  v1.0
*********************************************************************************************************
*/

#include "board.h"
#include "string.h"
#include "trace.h"
#include "gatt.h"
#include "profile_server.h"
#include "ir_service.h"
#include "gap.h"

/********************************************************************************************************
* local static variables defined here, only used in this source file.
********************************************************************************************************/
static P_FUN_SERVER_GENERAL_CB pfn_ir_svc_cb = NULL;
static const uint8_t GATT_UUID_IR_SERVICE[16] = {GATT_UUID128_IR_SERVICE};

/********************************************************************************************************
* global variables
********************************************************************************************************/
uint8_t ir_svc_handshake_values[16] = {0};

/**< @brief  profile/service definition.
*   here is an example of ir service table
*   including Write
*/
const T_ATTRIB_APPL ir_svc_attr_tbl[] =
{
    /*--------------------------IR Service ---------------------------*/
    /* <<Primary Service>>, .. 0*/
    {
        (ATTRIB_FLAG_VOID | ATTRIB_FLAG_LE),        /* wFlags */
        {                                           /* type_value */
            LO_WORD(GATT_UUID_PRIMARY_SERVICE),
            HI_WORD(GATT_UUID_PRIMARY_SERVICE),
        },
        UUID_128BIT_SIZE,                           /* bValueLen */
        (void *)GATT_UUID_IR_SERVICE,               /* pValueContext */
        GATT_PERM_READ                              /* wPermissions */
    },

    /* <<Characteristic>> 1 */
    {
        ATTRIB_FLAG_VALUE_INCL,                     /* wFlags */
        {                                           /* type_value */
            LO_WORD(GATT_UUID_CHARACTERISTIC),
            HI_WORD(GATT_UUID_CHARACTERISTIC),
            GATT_CHAR_PROP_WRITE,                  /* characteristic properties */
            /* characteristic UUID not needed here, is UUID of next attrib. */
        },
        1,                                          /* bValueLen */
        NULL,
        GATT_PERM_READ                              /* wPermissions */
    },

    /* IR Control 2 */
    {
        ATTRIB_FLAG_VALUE_APPL | ATTRIB_FLAG_UUID_128BIT, /* wFlags */
        {                                           /* type_value */
            GATT_UUID128_IR_PROG_CONTROL
        },
        0,                                          /* variable size */
        NULL,
        GATT_PERM_WRITE                             /* wPermissions */
    },

    /* <<Characteristic>> 3 */
    {
        ATTRIB_FLAG_VALUE_INCL,                     /* wFlags */
        {                                           /* type_value */
            LO_WORD(GATT_UUID_CHARACTERISTIC),
            HI_WORD(GATT_UUID_CHARACTERISTIC),
            GATT_CHAR_PROP_WRITE,                  /* characteristic properties */
            /* characteristic UUID not needed here, is UUID of next attrib. */
        },
        1,                                          /* bValueLen */
        NULL,
        GATT_PERM_READ                              /* wPermissions */
    },

    /* IR Key ID 4 */
    {
        ATTRIB_FLAG_VALUE_APPL | ATTRIB_FLAG_UUID_128BIT, /* wFlags */
        {                                           /* type_value */
            GATT_UUID128_IR_KEY_ID
        },
        0,                                          /* variable size */
        NULL,
        GATT_PERM_WRITE                             /* wPermissions */
    },

    /* <<Characteristic>> 5 */
    {
        ATTRIB_FLAG_VALUE_INCL,                     /* wFlags */
        {                                           /* type_value */
            LO_WORD(GATT_UUID_CHARACTERISTIC),
            HI_WORD(GATT_UUID_CHARACTERISTIC),
            GATT_CHAR_PROP_WRITE,                  /* characteristic properties */
            /* characteristic UUID not needed here, is UUID of next attrib. */
        },
        1,                                          /* bValueLen */
        NULL,
        GATT_PERM_READ                              /* wPermissions */
    },

    /* IR Code 6 */
    {
        ATTRIB_FLAG_VALUE_APPL | ATTRIB_FLAG_UUID_128BIT, /* wFlags */
        {                                           /* type_value */
            GATT_UUID128_IR_CODE
        },
        0,                                          /* variable size */
        NULL,
        GATT_PERM_WRITE                             /* wPermissions */
    },

    /* <<Characteristic>> 7 */
    {
        ATTRIB_FLAG_VALUE_INCL,                     /* wFlags */
        {                                           /* type_value */
            LO_WORD(GATT_UUID_CHARACTERISTIC),
            HI_WORD(GATT_UUID_CHARACTERISTIC),
            GATT_CHAR_PROP_WRITE,                  /* characteristic properties */
            /* characteristic UUID not needed here, is UUID of next attrib. */
        },
        1,                                          /* bValueLen */
        NULL,
        GATT_PERM_READ                              /* wPermissions */
    },

    /* IR Suppress 8 */
    {
        ATTRIB_FLAG_VALUE_APPL | ATTRIB_FLAG_UUID_128BIT, /* wFlags */
        {                                           /* type_value */
            GATT_UUID128_IR_SUPPRESS
        },
        0,                                          /* variable size */
        NULL,
        GATT_PERM_WRITE                             /* wPermissions */
    },

    /* <<Characteristic>> 9 */
    {
        ATTRIB_FLAG_VALUE_INCL,                     /* wFlags */
        {                                           /* type_value */
            LO_WORD(GATT_UUID_CHARACTERISTIC),
            HI_WORD(GATT_UUID_CHARACTERISTIC),
            GATT_CHAR_PROP_NOTIFY,                  /* characteristic properties */
            /* characteristic UUID not needed here, is UUID of next attrib. */
        },
        1,                                          /* bValueLen */
        NULL,
        GATT_PERM_READ                              /* wPermissions */
    },

    /* IR Key Event 10 */
    {
        ATTRIB_FLAG_VALUE_APPL | ATTRIB_FLAG_UUID_128BIT, /* wFlags */
        {                                           /* type_value */
            GATT_UUID128_IR_KEY_EVENT
        },
        0,                                          /* variable size */
        NULL,
        GATT_PERM_READ                         /* wPermissions */
    },

    /* client characteristic configuration  11*/
    {
        (ATTRIB_FLAG_VALUE_INCL |                   /* flags */
         ATTRIB_FLAG_CCCD_APPL),
        {                                           /* type_value */
            LO_WORD(GATT_UUID_CHAR_CLIENT_CONFIG),
            HI_WORD(GATT_UUID_CHAR_CLIENT_CONFIG),
            /* NOTE: this value has an instantiation for each client, a write to */
            /* this attribute does not modify this default value:                */
            LO_WORD(GATT_CLIENT_CHAR_CONFIG_DEFAULT), /* client char. config. bit field */
            HI_WORD(GATT_CLIENT_CHAR_CONFIG_DEFAULT)
        },
        2,                                          /* bValueLen */
        NULL,
        (GATT_PERM_READ | GATT_PERM_WRITE)          /* permissions */
    }
};

/**
 * @brief write characteristic data from service.
 *
 * @param ServiceID          ServiceID to be written.
 * @param iAttribIndex       Attribute index of characteristic.
 * @param wLength            length of value to be written.
 * @param pValue             value to be written.
 * @return Profile procedure result
*/
T_APP_RESULT  ir_svc_attr_write_cb(uint8_t conn_id, uint8_t service_id, uint16_t attrib_index,
                                   T_WRITE_TYPE write_type,
                                   uint16_t length, uint8_t *p_value, P_FUN_WRITE_IND_POST_PROC *p_write_ind_post_proc)
{
    bool handle = true;
    T_IR_CALLBACK_DATA callback_data;
    T_APP_RESULT  cause = APP_RESULT_SUCCESS;

    APP_PRINT_INFO1("[ir_svc_attr_write_cb] attrib_index is %d", attrib_index);

    if (GATT_SVC_IR_PROG_CONTROL_INDEX == attrib_index)
    {
        callback_data.msg_type = SERVICE_CALLBACK_TYPE_WRITE_CHAR_VALUE;
        callback_data.msg_data.write_msg.write_type = IR_WRITE_PROG_CONTROL;
        callback_data.msg_data.write_msg.write_parameter.report_data.len = length;
        callback_data.msg_data.write_msg.write_parameter.report_data.report = p_value;
    }
    else if (GATT_SVC_IR_KEY_ID_INDEX == attrib_index)
    {
        callback_data.msg_type = SERVICE_CALLBACK_TYPE_WRITE_CHAR_VALUE;
        callback_data.msg_data.write_msg.write_type = IR_WRITE_KEY_ID;
        callback_data.msg_data.write_msg.write_parameter.report_data.len = length;
        callback_data.msg_data.write_msg.write_parameter.report_data.report = p_value;
    }
    else if (GATT_SVC_IR_CODE_INDEX == attrib_index)
    {
        callback_data.msg_type = SERVICE_CALLBACK_TYPE_WRITE_CHAR_VALUE;
        callback_data.msg_data.write_msg.write_type = IR_WRITE_CODE;
        callback_data.msg_data.write_msg.write_parameter.report_data.len = length;
        callback_data.msg_data.write_msg.write_parameter.report_data.report = p_value;
    }
    else if (GATT_SVC_IR_SUPPRESS_INDEX == attrib_index)
    {
        callback_data.msg_type = SERVICE_CALLBACK_TYPE_WRITE_CHAR_VALUE;
        callback_data.msg_data.write_msg.write_type = IR_WRITE_SUPPRESS;
        callback_data.msg_data.write_msg.write_parameter.report_data.len = length;
        callback_data.msg_data.write_msg.write_parameter.report_data.report = p_value;
    }

    if ((pfn_ir_svc_cb) && (handle == true))
    {
        pfn_ir_svc_cb(service_id, (void *)&callback_data);
    }

    return cause;

}

/**
 * @brief update CCCD bits from stack.
 *
 * @param ServiceId          Service ID.
 * @param Index          Attribute index of characteristic data.
 * @param wCCCBits         CCCD bits from stack.
 * @return None
*/
void ir_svc_cccd_update_cb(uint8_t conn_id, T_SERVER_ID service_id, uint16_t index,
                           uint16_t ccc_bits)
{
    bool handle = true;
    T_IR_CALLBACK_DATA callback_data;
    callback_data.msg_type = SERVICE_CALLBACK_TYPE_INDIFICATION_NOTIFICATION;

    APP_PRINT_INFO2("[ir_svc_cccd_update_cb] index = %d, ccc_bits %x", index, ccc_bits);
    switch (index)
    {
    case GATT_SVC_IR_KEY_EVENT_CCCD_INDEX:
        {
            if (ccc_bits & GATT_CLIENT_CHAR_CONFIG_NOTIFY)
            {
                callback_data.msg_type = SERVICE_CALLBACK_TYPE_INDIFICATION_NOTIFICATION;
                callback_data.msg_data.notification_indification_index = IR_KEY_EVNET_NOTIFY_ENABLE;
            }
            else
            {
                callback_data.msg_type = SERVICE_CALLBACK_TYPE_INDIFICATION_NOTIFICATION;
                callback_data.msg_data.notification_indification_index = IR_KEY_EVNET_NOTIFY_DISABLE;
            }
            break;
        }
    default:
        {
            handle = false;
            break;
        }
    }

    if (pfn_ir_svc_cb && (handle == true))
    {
        /* Notify Application */
        pfn_ir_svc_cb(service_id, (void *)&callback_data);
    }

    return;
}

/**
 * @brief IR Service Callbacks.
*/
const T_FUN_GATT_SERVICE_CBS ir_svc_cbs =
{
    NULL,                   // Read callback function pointer
    ir_svc_attr_write_cb,   // Write callback function pointer
    ir_svc_cccd_update_cb   // CCCD update callback function pointer
};

/**
  * @brief       Add ir service to the BLE stack database.
  *
  *
  * @param[in]   p_func  Callback when service attribute was read, write or cccd update.
  * @return Service id generated by the BLE stack: @ref T_SERVER_ID.
  * @retval 0xFF Operation failure.
  * @retval Others Service id assigned by stack.
  *
  * <b>Example usage</b>
  * \code{.c}
     void profile_init()
     {
         server_init(1);
         bas_id = ir_svc_add_service(app_handle_profile_message);
     }
  * \endcode
  */
uint8_t ir_svc_add_service(void *p_func)
{
    uint8_t service_id;
    if (false == server_add_service(&service_id,
                                    (uint8_t *)ir_svc_attr_tbl,
                                    sizeof(ir_svc_attr_tbl),
                                    ir_svc_cbs))
    {
        APP_PRINT_INFO1("ir_svc_add_service: service_id %d", service_id);
        service_id = 0xff;
        return service_id;
    }
    pfn_ir_svc_cb = (P_FUN_SERVER_GENERAL_CB)p_func;
    return service_id;
}
