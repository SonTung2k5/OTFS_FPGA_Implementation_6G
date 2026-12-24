#!/usr/bin/env python3
"""Run Icarus testbenches per milestone: python3 tb/run_icarus.py g0"""
import os
import subprocess
import sys

CORE = ["rtl/common/fft_arbiter.v", "rtl/common/fft_row_core.v", "rtl/common/frame_ram.v", "rtl/common/iq_quant.v",
        "rtl/common/otfs_core.v", "rtl/tx/cp_insert.v", "rtl/tx/otfs_tx.v", "rtl/tx/prbs32.v", "rtl/tx/qpsk_mapper.v",
        "rtl/rx/ber_counter.v", "rtl/rx/cp_remove.v", "rtl/rx/otfs_rx.v", "rtl/rx/perf_counters.v",
        "rtl/rx/qpsk_demapper.v", "rtl/common/complex_mac.v", "rtl/common/fixed_div.v", "rtl/common/vec_alu.v",
        "rtl/common/vec_angle.v", "rtl/rx/cg_solver.v", "rtl/rx/chan_apply.v", "rtl/rx/channel_estimator.v",
        "rtl/rx/frame_sync.v", "rtl/rx/phase_nco.v", "rtl/tx/training_gen.v"]
TRANSPORT = ["rtl/transport/uart_tx.v", "rtl/transport/uart_rx.v", "rtl/transport/byte_fifo.v", "rtl/transport/crc32.v",
             "rtl/transport/cobs_codec.v", "rtl/transport/packet_endpoint.v"]

MILESTONES = {
    "g0": [("tb_reset_sync", ["tb/tb_reset_sync.v", "rtl/board/reset_sync.v"]),
           ("tb_uart_tx", ["tb/tb_uart_tx.v", "rtl/transport/uart_tx.v"]),
           ("tb_uart_rx", ["tb/tb_uart_rx.v", "rtl/transport/uart_rx.v"]),
           ("tb_byte_fifo", ["tb/tb_byte_fifo.v", "rtl/transport/byte_fifo.v"]),
           ("tb_crc32", ["tb/tb_crc32.v", "rtl/transport/crc32.v"]),
           ("tb_cobs", ["tb/tb_cobs.v", "rtl/transport/cobs_codec.v"]),
           ("tb_packet_endpoint", ["tb/tb_packet_endpoint.v", "rtl/transport/byte_fifo.v", "rtl/transport/packet_endpoint.v",
                                   "rtl/transport/cobs_codec.v", "rtl/transport/crc32.v"]),
           ("tb_frame_ctrl_g0", ["tb/tb_frame_ctrl_g0.v", "rtl/board/frame_ctrl.v"]),
           ("tb_top_g0", ["tb/tb_top_g0.v", "rtl/board/de2_115_top.v", "rtl/board/dac_playback.v", "rtl/board/reset_sync.v", "rtl/board/frame_ctrl.v",
                          *TRANSPORT, *CORE])],
    "g3": [("tb_loopback_selftest", ["tb/tb_loopback_selftest.v", "rtl/board/loopback_selftest.v", *CORE]),
           ("tb_top_selftest", ["tb/tb_top_selftest.v", "rtl/board/de2_115_top.v", "rtl/board/dac_playback.v", "rtl/board/reset_sync.v",
                                "rtl/board/frame_ctrl.v", "rtl/board/loopback_selftest.v", *TRANSPORT, *CORE])],
    "g4": [("tb_frame_ctrl", ["tb/tb_frame_ctrl.v", "rtl/board/frame_ctrl.v", *CORE]),
           ("tb_dac_playback", ["tb/tb_dac_playback.v", "rtl/board/dac_playback.v", "rtl/common/frame_ram.v"]),
           ("tb_top_g4", ["tb/tb_top_g4.v", "rtl/board/de2_115_top.v", "rtl/board/dac_playback.v", "rtl/board/reset_sync.v", "rtl/board/frame_ctrl.v",
                          *TRANSPORT, *CORE])],
    "g5": [("tb_frame_ctrl_g5", ["tb/tb_frame_ctrl_g5.v", "rtl/board/frame_ctrl.v", "tb/stubs/otfs_core_tapstub.v"])],
}


def run(tb, files):
    os.makedirs("build", exist_ok=True)
    vvp = f"build/{tb}.vvp"
    try:
        c = subprocess.run(["iverilog", "-g2001", "-I", "tb", "-o", vvp, *files],
                           capture_output=True, text=True, timeout=600)
        if c.returncode:
            print(c.stdout + c.stderr, end="")
            return False
        r = subprocess.run(["vvp", "-N", vvp], capture_output=True, text=True, timeout=600)
    except subprocess.TimeoutExpired:
        print(f"FAIL: {tb} timed out")
        return False
    print(r.stdout, end="")
    return any(l.startswith(f"PASS {tb}") for l in r.stdout.splitlines())


def main():
    if len(sys.argv) != 2 or sys.argv[1] not in MILESTONES:
        print(f"usage: run_icarus.py <{'|'.join(MILESTONES)}>")
        sys.exit(1)
    bad = [tb for tb, files in MILESTONES[sys.argv[1]] if not run(tb, files)]
    total = len(MILESTONES[sys.argv[1]])
    print(f"{total - len(bad)}/{total} passed" + (f"; FAILED: {', '.join(bad)}" if bad else ""))
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
