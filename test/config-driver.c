/* SPDX-License-Identifier: AGPL-3.0-or-later */
#include <string.h>
#include "tgc.h"

int main(void) {
    char value[TGC_CFG_VALUE];
    if (tgc_cfg_get("themes", "palette", value, sizeof value) < 0) return 1;
    return strcmp(value, "Tinkerglass") != 0;
}
