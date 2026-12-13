/* Host stand-in (feckless_netform 9035): wifi.h names an I2C handle in a
 * prototype netform never calls. */
#pragma once
typedef struct i2c_master_dev_t *i2c_master_dev_handle_t;
