// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_matrix.h for the primary calling header

#include "Vtb_matrix__pch.h"
#include "Vtb_matrix__Syms.h"
#include "Vtb_matrix___024root.h"

VL_INLINE_OPT VlCoroutine Vtb_matrix___024root___eval_initial__TOP__Vtiming__0(Vtb_matrix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root___eval_initial__TOP__Vtiming__0\n"); );
    // Init
    VlWide<3>/*95:0*/ __Vtemp_1;
    VlWide<3>/*95:0*/ __Vtemp_2;
    // Body
    if (VL_VALUEPLUSARGS_INW(2048, std::string{"vcd=%s"}, 
                             vlSelf->tb_matrix__DOT__vcdfile)) {
        vlSymsp->_vm_contextp__->dumpfile(VL_CVT_PACK_STR_NW(64, vlSelf->tb_matrix__DOT__vcdfile));
        vlSymsp->_traceDumpOpen();
    }
    __Vtemp_1[0U] = 0x743d2564U;
    __Vtemp_1[1U] = 0x66667365U;
    __Vtemp_1[2U] = 0x6fU;
    __Vtemp_2[0U] = 0x733d2564U;
    __Vtemp_2[1U] = 0x69746572U;
    __Vtemp_2[2U] = 0x6d61785fU;
    if (VL_UNLIKELY((((((((! VL_VALUEPLUSARGS_INW(2048, 
                                                  std::string{"rx=%s"}, 
                                                  vlSelf->tb_matrix__DOT__rxfile)) 
                          || (! VL_VALUEPLUSARGS_INI(32, 
                                                     std::string{"mode=%d"}, 
                                                     vlSelf->tb_matrix__DOT__mode))) 
                         || (! VL_VALUEPLUSARGS_INI(32, 
                                                    std::string{"train=%d"}, 
                                                    vlSelf->tb_matrix__DOT__train))) 
                        || (! VL_VALUEPLUSARGS_INI(32, 
                                                   std::string{"count=%d"}, 
                                                   vlSelf->tb_matrix__DOT__count))) 
                       || (! VL_VALUEPLUSARGS_INI(32, 
                                                  VL_CVT_PACK_STR_NW(3, __Vtemp_1), 
                                                  vlSelf->tb_matrix__DOT__offset))) 
                      || (! VL_VALUEPLUSARGS_INI(32, 
                                                 VL_CVT_PACK_STR_NW(3, __Vtemp_2), 
                                                 vlSelf->tb_matrix__DOT__max_iters))) 
                     || (! VL_VALUEPLUSARGS_INI(32, 
                                                std::string{"seed=%h"}, 
                                                vlSelf->tb_matrix__DOT__seed))))) {
        VL_STOP_MT("/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_matrix.v", 38, "");
    }
    VL_READMEM_N(true, 32, 8736, 0, VL_CVT_PACK_STR_NW(64, vlSelf->tb_matrix__DOT__rxfile)
                 ,  &(vlSelf->tb_matrix__DOT__samples)
                 , 0U, ((IData)(0x221fU) - VL_MULS_III(32, (IData)(0x1000U), 
                                                       ((IData)(1U) 
                                                        - vlSelf->tb_matrix__DOT__train))));
    if (VL_UNLIKELY(((1U == vlSelf->tb_matrix__DOT__mode) 
                     && VL_VALUEPLUSARGS_INW(2048, 
                                             std::string{"taps=%s"}, 
                                             vlSelf->tb_matrix__DOT__tapfile)))) {
        VL_READMEM_N(true, 80, 4, 0, VL_CVT_PACK_STR_NW(64, vlSelf->tb_matrix__DOT__tapfile)
                     ,  &(vlSelf->tb_matrix__DOT__taps)
                     , 0U, (vlSelf->tb_matrix__DOT__count 
                            - (IData)(1U)));
    }
    co_await vlSelf->__VtrigSched_h461d610d__0.trigger(0U, 
                                                       nullptr, 
                                                       "@(negedge tb_matrix.clk)", 
                                                       "/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_matrix.v", 
                                                       42);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    co_await vlSelf->__VtrigSched_h461d610d__0.trigger(0U, 
                                                       nullptr, 
                                                       "@(negedge tb_matrix.clk)", 
                                                       "/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_matrix.v", 
                                                       42);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    co_await vlSelf->__VtrigSched_h461d610d__0.trigger(0U, 
                                                       nullptr, 
                                                       "@(negedge tb_matrix.clk)", 
                                                       "/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_matrix.v", 
                                                       42);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    vlSelf->tb_matrix__DOT__rst = 0U;
    vlSelf->tb_matrix__DOT__tx_start = 1U;
    co_await vlSelf->__VtrigSched_h461d610d__0.trigger(0U, 
                                                       nullptr, 
                                                       "@(negedge tb_matrix.clk)", 
                                                       "/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_matrix.v", 
                                                       44);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    vlSelf->tb_matrix__DOT__tx_start = 0U;
    while ((4U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tstate))) {
        co_await vlSelf->__VtrigSched_h6bd4ce0f__0.trigger(1U, 
                                                           nullptr, 
                                                           "@([changed] (3'h4 == tb_matrix.dut.tstate))", 
                                                           "/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_matrix.v", 
                                                           45);
        vlSelf->__Vm_traceActivity[2U] = 1U;
    }
    co_await vlSelf->__VtrigSched_h461d610d__0.trigger(0U, 
                                                       nullptr, 
                                                       "@(negedge tb_matrix.clk)", 
                                                       "/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_matrix.v", 
                                                       46);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    co_await vlSelf->__VtrigSched_h461d610d__0.trigger(0U, 
                                                       nullptr, 
                                                       "@(negedge tb_matrix.clk)", 
                                                       "/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_matrix.v", 
                                                       46);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    if ((1U == vlSelf->tb_matrix__DOT__mode)) {
        vlSelf->tb_matrix__DOT__csi_we = 1U;
        vlSelf->tb_matrix__DOT__i = 0U;
        while (VL_LTS_III(32, vlSelf->tb_matrix__DOT__i, vlSelf->tb_matrix__DOT__count)) {
            vlSelf->tb_matrix__DOT__idx = (3U & vlSelf->tb_matrix__DOT__i);
            co_await vlSelf->__VtrigSched_h461d610d__0.trigger(0U, 
                                                               nullptr, 
                                                               "@(negedge tb_matrix.clk)", 
                                                               "/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_matrix.v", 
                                                               51);
            vlSelf->__Vm_traceActivity[2U] = 1U;
            vlSelf->tb_matrix__DOT__i = ((IData)(1U) 
                                         + vlSelf->tb_matrix__DOT__i);
        }
        vlSelf->tb_matrix__DOT__csi_we = 0U;
    }
    vlSelf->tb_matrix__DOT__rx_we = 1U;
    vlSelf->tb_matrix__DOT__i = 0U;
    while (VL_LTS_III(32, vlSelf->tb_matrix__DOT__i, 
                      ((IData)(0x2220U) - VL_MULS_III(32, (IData)(0x1000U), 
                                                      ((IData)(1U) 
                                                       - vlSelf->tb_matrix__DOT__train))))) {
        vlSelf->tb_matrix__DOT__addr = (0x3fffU & vlSelf->tb_matrix__DOT__i);
        co_await vlSelf->__VtrigSched_h461d610d__0.trigger(0U, 
                                                           nullptr, 
                                                           "@(negedge tb_matrix.clk)", 
                                                           "/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_matrix.v", 
                                                           58);
        vlSelf->__Vm_traceActivity[2U] = 1U;
        vlSelf->tb_matrix__DOT__i = ((IData)(1U) + vlSelf->tb_matrix__DOT__i);
    }
    vlSelf->tb_matrix__DOT__rx_we = 0U;
    vlSelf->tb_matrix__DOT__rx_start = 1U;
    co_await vlSelf->__VtrigSched_h461d610d__0.trigger(0U, 
                                                       nullptr, 
                                                       "@(negedge tb_matrix.clk)", 
                                                       "/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_matrix.v", 
                                                       61);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    vlSelf->tb_matrix__DOT__rx_start = 0U;
    while ((4U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))) {
        co_await vlSelf->__VtrigSched_h130f1dcd__0.trigger(1U, 
                                                           nullptr, 
                                                           "@([changed] (3'h4 == tb_matrix.dut.rstate))", 
                                                           "/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_matrix.v", 
                                                           62);
        vlSelf->__Vm_traceActivity[2U] = 1U;
    }
    co_await vlSelf->__VtrigSched_h461d610d__0.trigger(0U, 
                                                       nullptr, 
                                                       "@(negedge tb_matrix.clk)", 
                                                       "/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_matrix.v", 
                                                       63);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    VL_WRITEF("RES flags=%0# checked=%0# errors=%0# iters=%0# offset=%0# taps=%0# tx_cyc=%0# rx_cyc=%0# clip_tx=%0# clip_rx=%0#\n",
              32,vlSelf->tb_matrix__DOT__flags,32,(
                                                   (0U 
                                                    == 
                                                    (7U 
                                                     & vlSelf->tb_matrix__DOT__flags))
                                                    ? vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__bits
                                                    : 0U),
              32,((0U == (7U & vlSelf->tb_matrix__DOT__flags))
                   ? vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__errors
                   : 0U),8,(IData)(vlSelf->tb_matrix__DOT__iters),
              16,vlSelf->tb_matrix__DOT__sync_offset,
              8,(IData)(vlSelf->tb_matrix__DOT__tap_count),
              32,vlSelf->tb_matrix__DOT__tx_cyc,32,
              vlSelf->tb_matrix__DOT__rx_cyc,32,vlSelf->tb_matrix__DOT__clip_tx,
              32,vlSelf->tb_matrix__DOT__clip_rx);
    vlSelf->tb_matrix__DOT__i = 0U;
    while ((vlSelf->tb_matrix__DOT__i < (IData)(vlSelf->tb_matrix__DOT__tap_count))) {
        vlSelf->tb_matrix__DOT__raddr = (3U & vlSelf->tb_matrix__DOT__i);
        co_await vlSelf->__VtrigSched_h461d610d__0.trigger(0U, 
                                                           nullptr, 
                                                           "@(negedge tb_matrix.clk)", 
                                                           "/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_matrix.v", 
                                                           68);
        vlSelf->__Vm_traceActivity[2U] = 1U;
        VL_WRITEF("TAP %0d %020x\n",32,vlSelf->tb_matrix__DOT__i,
                  80,vlSelf->tb_matrix__DOT__tap_rdata.data());
        vlSelf->tb_matrix__DOT__i = ((IData)(1U) + vlSelf->tb_matrix__DOT__i);
    }
    VL_FINISH_MT("/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_matrix.v", 71, "");
    vlSelf->__Vm_traceActivity[2U] = 1U;
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_matrix___024root___dump_triggers__act(Vtb_matrix___024root* vlSelf);
#endif  // VL_DEBUG

void Vtb_matrix___024root___eval_triggers__act(Vtb_matrix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root___eval_triggers__act\n"); );
    // Body
    CData/*0:0*/ __Vtrigcurrexpr_hfbe39971__0;
    __Vtrigcurrexpr_hfbe39971__0 = 0;
    CData/*0:0*/ __Vtrigcurrexpr_h9328e9bb__0;
    __Vtrigcurrexpr_h9328e9bb__0 = 0;
    __Vtrigcurrexpr_hfbe39971__0 = (4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tstate));
    __Vtrigcurrexpr_h9328e9bb__0 = (4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate));
    vlSelf->__VactTriggered.set(0U, ((IData)(vlSelf->tb_matrix__DOT__clk) 
                                     & (~ (IData)(vlSelf->__Vtrigprevexpr___TOP__tb_matrix__DOT__clk__0))));
    vlSelf->__VactTriggered.set(1U, ((~ (IData)(vlSelf->tb_matrix__DOT__clk)) 
                                     & (IData)(vlSelf->__Vtrigprevexpr___TOP__tb_matrix__DOT__clk__0)));
    vlSelf->__VactTriggered.set(2U, ((IData)(__Vtrigcurrexpr_hfbe39971__0) 
                                     != (IData)(vlSelf->__Vtrigprevexpr_hfbe39971__0)));
    vlSelf->__VactTriggered.set(3U, ((IData)(__Vtrigcurrexpr_h9328e9bb__0) 
                                     != (IData)(vlSelf->__Vtrigprevexpr_h9328e9bb__0)));
    vlSelf->__VactTriggered.set(4U, vlSelf->__VdlySched.awaitingCurrentTime());
    vlSelf->__Vtrigprevexpr___TOP__tb_matrix__DOT__clk__0 
        = vlSelf->tb_matrix__DOT__clk;
    vlSelf->__Vtrigprevexpr_hfbe39971__0 = __Vtrigcurrexpr_hfbe39971__0;
    vlSelf->__Vtrigprevexpr_h9328e9bb__0 = __Vtrigcurrexpr_h9328e9bb__0;
    if (VL_UNLIKELY((1U & (~ (IData)(vlSelf->__VactDidInit))))) {
        vlSelf->__VactDidInit = 1U;
        vlSelf->__VactTriggered.set(2U, 1U);
        vlSelf->__VactTriggered.set(3U, 1U);
    }
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_matrix___024root___dump_triggers__act(vlSelf);
    }
#endif
}
