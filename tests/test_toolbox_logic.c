#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "toolbox_logic.h"

static void test_score(void)
{
    char buf[16];

    tb_format_score(1525.726598f, buf, sizeof(buf));
    assert(strcmp(buf, "1525.7") == 0);

    tb_format_score(0.209182f, buf, sizeof(buf));
    assert(strcmp(buf, "0.21") == 0);

    tb_format_score(68.0f, buf, sizeof(buf));
    assert(strcmp(buf, "68") == 0);

    tb_format_score(9.5f, buf, sizeof(buf));
    assert(strcmp(buf, "9.50") == 0);
}

static void test_bars(void)
{
    assert(tb_bar_height(0, 100, 48, 3) == 0);
    assert(tb_bar_height(50, 100, 48, 3) == 24);
    assert(tb_bar_height(1, 100, 48, 3) == 3);
    assert(tb_bar_height(1000, 100, 48, 3) == 48);

    const int values[] = {3, 9, 1, 7};
    assert(tb_max_int(values, 4) == 9);
    assert(tb_max_int(NULL, 0) == 0);
}

static void test_dates(void)
{
    char buf[8];
    tb_short_date("2026-10-23", buf, sizeof(buf));
    assert(strcmp(buf, "10-23") == 0);

    tb_short_date("2026-10-23T16:00:00Z", buf, sizeof(buf));
    assert(strcmp(buf, "10-23") == 0);

    tb_short_date("bad", buf, sizeof(buf));
    assert(strcmp(buf, "—") == 0);
}

static void test_clamp(void)
{
    assert(tb_clamp_int(-5, 0, 100) == 0);
    assert(tb_clamp_int(42, 0, 100) == 42);
    assert(tb_clamp_int(500, 0, 100) == 100);
}

static void test_session_password_alphabet(void)
{
    size_t counts[256] = {0};
    uint8_t bytes[TB_AP_PASSWORD_LENGTH];
    char password[TB_AP_PASSWORD_LENGTH + 1];
    for (int sample = 0; sample < 256; ++sample) {
        for (size_t j = 0; j < sizeof(bytes); ++j) {
            bytes[j] = (uint8_t)(sample + j);
        }
        tb_encode_ap_password(bytes, password);
        assert(strlen(password) == TB_AP_PASSWORD_LENGTH);
        for (size_t j = 0; j < sizeof(bytes); ++j) {
            assert(strchr("23456789ABCDEFGHJKLMNPQRSTUVWXYZ", password[j]) != NULL);
            assert(j == 0 || password[j] != password[j - 1]);
        }
        ++counts[(unsigned char)password[0]];
    }
    size_t distinct = 0;
    for (size_t i = 0; i < sizeof(counts) / sizeof(counts[0]); ++i) {
        if (counts[i]) {
            ++distinct;
            assert(counts[i] == 8);
        }
    }
    assert(distinct == 32);
}

int main(void)
{
    test_session_password_alphabet();
    test_score();
    test_bars();
    test_dates();
    test_clamp();
    puts("toolbox logic tests: PASS");
    return 0;
}
