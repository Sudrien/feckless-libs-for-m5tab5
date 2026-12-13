/* For the warn build only (feckless_netform 9035): the network handler's
 * fake esp_err.h has no esp_err_to_name, which the real one does. */
#pragma once
const char *esp_err_to_name(int e);
