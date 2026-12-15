import unittest
from check_board_log import HDC, ORDERS, parse


def example():
    return [HDC] + [
        f"BATCH round={i} slot={s} method={m} scans=256 cycles={i+100+s} receipt=5ac1ca85"
        for i in range(24) for s,m in enumerate(ORDERS[i % 6])
    ] + ["BENCH_PASS rounds=24 methods=3 timer_hz=80000000"]


class ReceiptTests(unittest.TestCase):
    def test_complete_crlf(self):
        hz, v = parse("\r\n".join(["ESP-ROM:esp32s3", "*** Booting Zephyr OS ***"] + example()))
        self.assertEqual(hz, 80000000)
        self.assertEqual([len(x) for x in v.values()], [24,24,24])
        self.assertEqual(v["c_word"][:3], [100,101,103])

    def test_isolated_rom_reset_rejected_only_after_fixture(self):
        marker = "rst:0x15 (USB_UART_CHIP_RESET),boot:0x8 (SPI_FAST_FLASH_BOOT)"
        a = example()
        parse("\n".join([marker] + a))
        for at in (4, len(a)):
            with self.subTest(at=at), self.assertRaisesRegex(ValueError, "additional boot"):
                parse("\n".join(a[:at] + [marker] + a[at:]))

    def test_reject_stale_wrong_truncated(self):
        a = example()
        variants = [a[:-1], a[:6]+a[7:], a+a, a+["ESP-ROM:esp32s3"],
                    a+["Guru Meditation Error"], a[:2]+["BENCH_FAIL round=0"]+a[3:]]
        for x,y in [("fixture=ffcc7911", "fixture=00000000"), ("receipt=5ac1ca85","receipt=aaaa0000"),
                    ("cycles=100","cycles=0"), ("c_word","c_group"), ("slot=0","slot=1"),
                    ("timer_hz=80000000","timer_hz=0")]:
            edited = "\n".join(a).replace(x,y,1)
            variants.append(edited.splitlines())
        for i, variant in enumerate(variants):
            with self.subTest(i=i), self.assertRaises(ValueError):
                parse("\n".join(variant))


if __name__ == "__main__":
    unittest.main()
