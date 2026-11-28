"""Check the credential wiring that pure encoding tests cannot exercise."""
from pathlib import Path
import re
import unittest

ROOT = Path(__file__).resolve().parents[1] / "main"


class ProvisioningTests(unittest.TestCase):
    def setUp(self):
        self.portal = (ROOT / "toolbox_portal.c").read_text()
        self.ui = (ROOT / "toolbox_ui.c").read_text()

    def test_entropy_is_sampled_before_button_adc_and_network(self):
        main = (ROOT / "main.c").read_text().split("void app_main(void)", 1)[1]
        prepare = main.index("tb_portal_prepare_password();")
        self.assertLess(prepare, main.index("bsp_button_init("))
        self.assertLess(prepare, main.index("tb_net_start("))
        start = self.portal.index("bootloader_random_enable();")
        sample = self.portal.index("esp_fill_random(entropy, sizeof(entropy));")
        stop = self.portal.index("bootloader_random_disable();")
        self.assertLess(start, sample)
        self.assertLess(sample, stop)
        self.assertLess(stop, self.portal.index("tb_encode_ap_password(entropy, s_password);"))

    def test_wifi_and_local_label_use_one_session_secret(self):
        self.assertIn("memcpy(ap.ap.password, s_password, sizeof(s_password));", self.portal)
        self.assertIn("WIFI_AUTH_WPA2_PSK", self.portal)
        self.assertIn('return s_active ? s_password : "";', self.portal)
        self.assertRegex(self.ui, r"lv_label_set_text_fmt\(s_portal_password_label,[^;]+tb_portal_password\(\)")
        self.assertIn("lv_qrcode_set_data(s_portal_qr, \"http://192.168.4.1/\")", self.ui)

    def test_password_never_reaches_serial_or_web_response(self):
        for source in (self.portal, self.ui):
            calls = re.findall(r"(?:ESP_LOG[A-Z]|httpd_resp_send\w*|lv_qrcode_set_data)\s*\([^;]*?\);", source, re.S)
            for call in calls:
                self.assertNotRegex(call, r"\bs_password\b|tb_portal_password\(|ap\.ap\.password")


if __name__ == "__main__":
    unittest.main()
