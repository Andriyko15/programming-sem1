#include <stdio.h>
#include <stdint.h>

#define BIT_SET_CONFIG   7U
#define BIT_CLEAR_LOCK   3U
#define BIT_TOGGLE_MODE  19U
#define BIT_STATUS_CHECK 2U

void print_register_bin(uint32_t reg) {
    for (int i = 31; i >= 0; i--) {
        printf("%u", (reg >> i) & 1U);
        if (i % 4 == 0 && i != 0) {
            printf(" ");
        }
    }
}

void configure_register(uint32_t *reg) {
    if (reg == NULL) {
        return;
    }

    *reg |= (1U << BIT_SET_CONFIG);
    *reg &= ~(1U << BIT_CLEAR_LOCK);
    *reg ^= (1U << BIT_TOGGLE_MODE);
}

int check_status_flag(const uint32_t *reg, uint8_t bit_pos) {
    if (reg == NULL || bit_pos >= 32U) {
        return 0;
    }

    return (int)((*reg >> bit_pos) & 1U);
}

int main(void) {
    uint32_t ctrl_reg = (1U << 3) | (1U << 19) | (1U << 2);

    printf("Do modyfikatsii:\n");
    printf("  HEX: 0x%08X\n", ctrl_reg);
    printf("  BIN: ");
    print_register_bin(ctrl_reg);
    printf("\n\n");

    configure_register(&ctrl_reg);

    printf("Pislia modyfikatsii (set 7, clear 3, toggle 19):\n");
    printf("  HEX: 0x%08X\n", ctrl_reg);
    printf("  BIN: ");
    print_register_bin(ctrl_reg);
    printf("\n\n");

    int flag_state = check_status_flag(&ctrl_reg, BIT_STATUS_CHECK);
    printf("Stan statusnoho bita %u: %d\n", BIT_STATUS_CHECK, flag_state);

    return 0;
}