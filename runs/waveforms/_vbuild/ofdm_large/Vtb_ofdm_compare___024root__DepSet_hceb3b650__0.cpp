// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_ofdm_compare.h for the primary calling header

#include "Vtb_ofdm_compare__pch.h"
#include "Vtb_ofdm_compare__Syms.h"
#include "Vtb_ofdm_compare___024root.h"

VL_INLINE_OPT VlCoroutine Vtb_ofdm_compare___024root___eval_initial__TOP__Vtiming__0(Vtb_ofdm_compare___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root___eval_initial__TOP__Vtiming__0\n"); );
    // Init
    VlWide<3>/*95:0*/ __Vtemp_2;
    // Body
    if (VL_VALUEPLUSARGS_INW(2048, std::string{"vcd=%s"}, 
                             vlSelf->tb_ofdm_compare__DOT__vcdfile)) {
        vlSymsp->_vm_contextp__->dumpfile(VL_CVT_PACK_STR_NW(64, vlSelf->tb_ofdm_compare__DOT__vcdfile));
        vlSymsp->_traceDumpOpen();
    }
    if (VL_UNLIKELY(((! VL_VALUEPLUSARGS_INI(32, std::string{"phase=%d"}, 
                                             vlSelf->tb_ofdm_compare__DOT__phase)) 
                     || (! VL_VALUEPLUSARGS_INI(32, 
                                                std::string{"seed=%h"}, 
                                                vlSelf->tb_ofdm_compare__DOT__seed))))) {
        VL_STOP_MT("/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_ofdm_compare.v", 35, "");
    }
    co_await vlSelf->__VtrigSched_h02fe27b0__0.trigger(0U, 
                                                       nullptr, 
                                                       "@(negedge tb_ofdm_compare.clk)", 
                                                       "/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_ofdm_compare.v", 
                                                       36);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    co_await vlSelf->__VtrigSched_h02fe27b0__0.trigger(0U, 
                                                       nullptr, 
                                                       "@(negedge tb_ofdm_compare.clk)", 
                                                       "/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_ofdm_compare.v", 
                                                       36);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    co_await vlSelf->__VtrigSched_h02fe27b0__0.trigger(0U, 
                                                       nullptr, 
                                                       "@(negedge tb_ofdm_compare.clk)", 
                                                       "/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_ofdm_compare.v", 
                                                       36);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    vlSelf->tb_ofdm_compare__DOT__rst = 0U;
    vlSelf->tb_ofdm_compare__DOT__tx_start = 1U;
    co_await vlSelf->__VtrigSched_h02fe27b0__0.trigger(0U, 
                                                       nullptr, 
                                                       "@(negedge tb_ofdm_compare.clk)", 
                                                       "/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_ofdm_compare.v", 
                                                       38);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    vlSelf->tb_ofdm_compare__DOT__tx_start = 0U;
    while ((4U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tstate))) {
        co_await vlSelf->__VtrigSched_h7024fd61__0.trigger(1U, 
                                                           nullptr, 
                                                           "@([changed] (3'h4 == tb_ofdm_compare.dut.tstate))", 
                                                           "/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_ofdm_compare.v", 
                                                           39);
        vlSelf->__Vm_traceActivity[2U] = 1U;
    }
    co_await vlSelf->__VtrigSched_h02fe27b0__0.trigger(0U, 
                                                       nullptr, 
                                                       "@(negedge tb_ofdm_compare.clk)", 
                                                       "/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_ofdm_compare.v", 
                                                       40);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    co_await vlSelf->__VtrigSched_h02fe27b0__0.trigger(0U, 
                                                       nullptr, 
                                                       "@(negedge tb_ofdm_compare.clk)", 
                                                       "/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_ofdm_compare.v", 
                                                       40);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    if (VL_UNLIKELY((0U == vlSelf->tb_ofdm_compare__DOT__phase))) {
        if (VL_UNLIKELY((! VL_VALUEPLUSARGS_INW(2048, 
                                                std::string{"txout=%s"}, 
                                                vlSelf->tb_ofdm_compare__DOT__txout_file)))) {
            VL_STOP_MT("/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_ofdm_compare.v", 44, "");
        }
        vlSelf->tb_ofdm_compare__DOT__fd = VL_FOPEN_NN(
                                                       VL_CVT_PACK_STR_NW(64, vlSelf->tb_ofdm_compare__DOT__txout_file)
                                                       , 
                                                       std::string{"w"});
        ;
        vlSelf->tb_ofdm_compare__DOT__i = 0U;
        while (VL_GTS_III(32, 0x1200U, vlSelf->tb_ofdm_compare__DOT__i)) {
            vlSelf->tb_ofdm_compare__DOT__tx_addr = 
                (0x1fffU & vlSelf->tb_ofdm_compare__DOT__i);
            co_await vlSelf->__VtrigSched_h02fe27b0__0.trigger(0U, 
                                                               nullptr, 
                                                               "@(negedge tb_ofdm_compare.clk)", 
                                                               "/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_ofdm_compare.v", 
                                                               48);
            vlSelf->__Vm_traceActivity[2U] = 1U;
            VL_FWRITEF(vlSelf->tb_ofdm_compare__DOT__fd,"%08x\n",
                       32,vlSelf->tb_ofdm_compare__DOT__txr_rdata);
            vlSelf->tb_ofdm_compare__DOT__i = ((IData)(1U) 
                                               + vlSelf->tb_ofdm_compare__DOT__i);
        }
        VL_FCLOSE_I(vlSelf->tb_ofdm_compare__DOT__fd); VL_WRITEF("TX_DONE tx_len=%0# tx_cyc=%0# clip_tx=%0#\n",
                                                                 16,
                                                                 vlSelf->tb_ofdm_compare__DOT__tx_len,
                                                                 32,
                                                                 vlSelf->tb_ofdm_compare__DOT__tx_cyc,
                                                                 32,
                                                                 vlSelf->tb_ofdm_compare__DOT__clip_tx);
        VL_FINISH_MT("/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_ofdm_compare.v", 53, "");
    } else {
        __Vtemp_2[0U] = 0x743d2564U;
        __Vtemp_2[1U] = 0x66667365U;
        __Vtemp_2[2U] = 0x6fU;
        if (VL_UNLIKELY(((((! VL_VALUEPLUSARGS_INW(2048, 
                                                   std::string{"rx=%s"}, 
                                                   vlSelf->tb_ofdm_compare__DOT__rxfile)) 
                           || (! VL_VALUEPLUSARGS_INI(32, 
                                                      std::string{"mode=%d"}, 
                                                      vlSelf->tb_ofdm_compare__DOT__mode))) 
                          || (! VL_VALUEPLUSARGS_INI(32, 
                                                     std::string{"count=%d"}, 
                                                     vlSelf->tb_ofdm_compare__DOT__count))) 
                         || (! VL_VALUEPLUSARGS_INI(32, 
                                                    VL_CVT_PACK_STR_NW(3, __Vtemp_2), 
                                                    vlSelf->tb_ofdm_compare__DOT__offset))))) {
            VL_STOP_MT("/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_ofdm_compare.v", 57, "");
        }
        VL_READMEM_N(true, 32, 4640, 0, VL_CVT_PACK_STR_NW(64, vlSelf->tb_ofdm_compare__DOT__rxfile)
                     ,  &(vlSelf->tb_ofdm_compare__DOT__samples)
                     , 0U, 0x121fU);
        if (VL_UNLIKELY(((1U == vlSelf->tb_ofdm_compare__DOT__mode) 
                         && VL_VALUEPLUSARGS_INW(2048, 
                                                 std::string{"taps=%s"}, 
                                                 vlSelf->tb_ofdm_compare__DOT__tapfile)))) {
            VL_READMEM_N(true, 80, 4, 0, VL_CVT_PACK_STR_NW(64, vlSelf->tb_ofdm_compare__DOT__tapfile)
                         ,  &(vlSelf->tb_ofdm_compare__DOT__taps)
                         , 0U, (vlSelf->tb_ofdm_compare__DOT__count 
                                - (IData)(1U)));
        }
        if ((1U == vlSelf->tb_ofdm_compare__DOT__mode)) {
            vlSelf->tb_ofdm_compare__DOT__csi_we = 1U;
            vlSelf->tb_ofdm_compare__DOT__i = 0U;
            while (VL_LTS_III(32, vlSelf->tb_ofdm_compare__DOT__i, vlSelf->tb_ofdm_compare__DOT__count)) {
                vlSelf->tb_ofdm_compare__DOT__idx = 
                    (3U & vlSelf->tb_ofdm_compare__DOT__i);
                co_await vlSelf->__VtrigSched_h02fe27b0__0.trigger(0U, 
                                                                   nullptr, 
                                                                   "@(negedge tb_ofdm_compare.clk)", 
                                                                   "/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_ofdm_compare.v", 
                                                                   65);
                vlSelf->__Vm_traceActivity[2U] = 1U;
                vlSelf->tb_ofdm_compare__DOT__i = ((IData)(1U) 
                                                   + vlSelf->tb_ofdm_compare__DOT__i);
            }
            vlSelf->tb_ofdm_compare__DOT__csi_we = 0U;
        }
        vlSelf->tb_ofdm_compare__DOT__rx_we = 1U;
        vlSelf->tb_ofdm_compare__DOT__i = 0U;
        while (VL_GTS_III(32, 0x1220U, vlSelf->tb_ofdm_compare__DOT__i)) {
            vlSelf->tb_ofdm_compare__DOT__rx_addr = 
                (0x1fffU & vlSelf->tb_ofdm_compare__DOT__i);
            co_await vlSelf->__VtrigSched_h02fe27b0__0.trigger(0U, 
                                                               nullptr, 
                                                               "@(negedge tb_ofdm_compare.clk)", 
                                                               "/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_ofdm_compare.v", 
                                                               72);
            vlSelf->__Vm_traceActivity[2U] = 1U;
            vlSelf->tb_ofdm_compare__DOT__i = ((IData)(1U) 
                                               + vlSelf->tb_ofdm_compare__DOT__i);
        }
        vlSelf->tb_ofdm_compare__DOT__rx_we = 0U;
        vlSelf->tb_ofdm_compare__DOT__rx_start = 1U;
        co_await vlSelf->__VtrigSched_h02fe27b0__0.trigger(0U, 
                                                           nullptr, 
                                                           "@(negedge tb_ofdm_compare.clk)", 
                                                           "/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_ofdm_compare.v", 
                                                           75);
        vlSelf->__Vm_traceActivity[2U] = 1U;
        vlSelf->tb_ofdm_compare__DOT__rx_start = 0U;
        while ((5U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))) {
            co_await vlSelf->__VtrigSched_ha1f19267__0.trigger(1U, 
                                                               nullptr, 
                                                               "@([changed] (3'h5 == tb_ofdm_compare.dut.rstate))", 
                                                               "/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_ofdm_compare.v", 
                                                               76);
            vlSelf->__Vm_traceActivity[2U] = 1U;
        }
        co_await vlSelf->__VtrigSched_h02fe27b0__0.trigger(0U, 
                                                           nullptr, 
                                                           "@(negedge tb_ofdm_compare.clk)", 
                                                           "/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_ofdm_compare.v", 
                                                           77);
        vlSelf->__Vm_traceActivity[2U] = 1U;
        VL_WRITEF("RX_DONE checked=%0# errors=%0# tx_cyc=%0# rx_cyc=%0# clip_tx=%0# clip_rx=%0#\n",
                  32,vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__bits,
                  32,vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__errors,
                  32,vlSelf->tb_ofdm_compare__DOT__tx_cyc,
                  32,vlSelf->tb_ofdm_compare__DOT__rx_cyc,
                  32,vlSelf->tb_ofdm_compare__DOT__clip_tx,
                  32,vlSelf->tb_ofdm_compare__DOT__clip_rx);
        VL_FINISH_MT("/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_ofdm_compare.v", 80, "");
    }
    vlSelf->__Vm_traceActivity[2U] = 1U;
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_ofdm_compare___024root___dump_triggers__act(Vtb_ofdm_compare___024root* vlSelf);
#endif  // VL_DEBUG

void Vtb_ofdm_compare___024root___eval_triggers__act(Vtb_ofdm_compare___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root___eval_triggers__act\n"); );
    // Body
    CData/*0:0*/ __Vtrigcurrexpr_hf812c94f__0;
    __Vtrigcurrexpr_hf812c94f__0 = 0;
    CData/*0:0*/ __Vtrigcurrexpr_h46465c49__0;
    __Vtrigcurrexpr_h46465c49__0 = 0;
    __Vtrigcurrexpr_hf812c94f__0 = (4U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tstate));
    __Vtrigcurrexpr_h46465c49__0 = (5U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate));
    vlSelf->__VactTriggered.set(0U, ((IData)(vlSelf->tb_ofdm_compare__DOT__clk) 
                                     & (~ (IData)(vlSelf->__Vtrigprevexpr___TOP__tb_ofdm_compare__DOT__clk__0))));
    vlSelf->__VactTriggered.set(1U, ((~ (IData)(vlSelf->tb_ofdm_compare__DOT__clk)) 
                                     & (IData)(vlSelf->__Vtrigprevexpr___TOP__tb_ofdm_compare__DOT__clk__0)));
    vlSelf->__VactTriggered.set(2U, ((IData)(__Vtrigcurrexpr_hf812c94f__0) 
                                     != (IData)(vlSelf->__Vtrigprevexpr_hf812c94f__0)));
    vlSelf->__VactTriggered.set(3U, ((IData)(__Vtrigcurrexpr_h46465c49__0) 
                                     != (IData)(vlSelf->__Vtrigprevexpr_h46465c49__0)));
    vlSelf->__VactTriggered.set(4U, vlSelf->__VdlySched.awaitingCurrentTime());
    vlSelf->__Vtrigprevexpr___TOP__tb_ofdm_compare__DOT__clk__0 
        = vlSelf->tb_ofdm_compare__DOT__clk;
    vlSelf->__Vtrigprevexpr_hf812c94f__0 = __Vtrigcurrexpr_hf812c94f__0;
    vlSelf->__Vtrigprevexpr_h46465c49__0 = __Vtrigcurrexpr_h46465c49__0;
    if (VL_UNLIKELY((1U & (~ (IData)(vlSelf->__VactDidInit))))) {
        vlSelf->__VactDidInit = 1U;
        vlSelf->__VactTriggered.set(2U, 1U);
        vlSelf->__VactTriggered.set(3U, 1U);
    }
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_ofdm_compare___024root___dump_triggers__act(vlSelf);
    }
#endif
}
