// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_ofdm_compare.h for the primary calling header

#include "Vtb_ofdm_compare__pch.h"
#include "Vtb_ofdm_compare___024root.h"

VlCoroutine Vtb_ofdm_compare___024root___eval_initial__TOP__Vtiming__0(Vtb_ofdm_compare___024root* vlSelf);
VlCoroutine Vtb_ofdm_compare___024root___eval_initial__TOP__Vtiming__1(Vtb_ofdm_compare___024root* vlSelf);
VlCoroutine Vtb_ofdm_compare___024root___eval_initial__TOP__Vtiming__2(Vtb_ofdm_compare___024root* vlSelf);

void Vtb_ofdm_compare___024root___eval_initial(Vtb_ofdm_compare___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root___eval_initial\n"); );
    // Body
    vlSelf->__Vm_traceActivity[1U] = 1U;
    Vtb_ofdm_compare___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    Vtb_ofdm_compare___024root___eval_initial__TOP__Vtiming__1(vlSelf);
    Vtb_ofdm_compare___024root___eval_initial__TOP__Vtiming__2(vlSelf);
    vlSelf->__Vtrigprevexpr___TOP__tb_ofdm_compare__DOT__clk__0 
        = vlSelf->tb_ofdm_compare__DOT__clk;
    vlSelf->__Vtrigprevexpr_hf812c94f__0 = (4U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tstate));
    vlSelf->__Vtrigprevexpr_h46465c49__0 = (5U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate));
}

VL_INLINE_OPT VlCoroutine Vtb_ofdm_compare___024root___eval_initial__TOP__Vtiming__1(Vtb_ofdm_compare___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root___eval_initial__TOP__Vtiming__1\n"); );
    // Body
    co_await vlSelf->__VdlySched.delay(0xba43b7400ULL, 
                                       nullptr, "/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_ofdm_compare.v", 
                                       83);
    VL_WRITEF("FAIL timeout\n");
    VL_STOP_MT("/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_ofdm_compare.v", 83, "");
}

VL_INLINE_OPT VlCoroutine Vtb_ofdm_compare___024root___eval_initial__TOP__Vtiming__2(Vtb_ofdm_compare___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root___eval_initial__TOP__Vtiming__2\n"); );
    // Body
    while (1U) {
        co_await vlSelf->__VdlySched.delay(0x2710ULL, 
                                           nullptr, 
                                           "/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_ofdm_compare.v", 
                                           16);
        vlSelf->tb_ofdm_compare__DOT__clk = (1U & (~ (IData)(vlSelf->tb_ofdm_compare__DOT__clk)));
    }
}

VL_INLINE_OPT void Vtb_ofdm_compare___024root___act_comb__TOP__0(Vtb_ofdm_compare___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root___act_comb__TOP__0\n"); );
    // Body
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__go_tx = 
        ((IData)(vlSelf->tb_ofdm_compare__DOT__tx_start) 
         & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__idle));
    vlSelf->tb_ofdm_compare__DOT____Vcellinp__dut__rxw_wdata 
        = ((0x121fU >= (IData)(vlSelf->tb_ofdm_compare__DOT__rx_addr))
            ? vlSelf->tb_ofdm_compare__DOT__samples
           [vlSelf->tb_ofdm_compare__DOT__rx_addr] : 0U);
    vlSelf->tb_ofdm_compare__DOT____Vcellinp__dut__csi_wdata[0U] 
        = vlSelf->tb_ofdm_compare__DOT__taps[vlSelf->tb_ofdm_compare__DOT__idx][0U];
    vlSelf->tb_ofdm_compare__DOT____Vcellinp__dut__csi_wdata[1U] 
        = vlSelf->tb_ofdm_compare__DOT__taps[vlSelf->tb_ofdm_compare__DOT__idx][1U];
    vlSelf->tb_ofdm_compare__DOT____Vcellinp__dut__csi_wdata[2U] 
        = vlSelf->tb_ofdm_compare__DOT__taps[vlSelf->tb_ofdm_compare__DOT__idx][2U];
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__go_rx = 
        ((IData)(vlSelf->tb_ofdm_compare__DOT__rx_start) 
         & ((~ (IData)(vlSelf->tb_ofdm_compare__DOT__tx_start)) 
            & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__idle)));
}

void Vtb_ofdm_compare___024root___eval_act(Vtb_ofdm_compare___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root___eval_act\n"); );
    // Body
    if ((0xeULL & vlSelf->__VactTriggered.word(0U))) {
        Vtb_ofdm_compare___024root___act_comb__TOP__0(vlSelf);
    }
}

VL_INLINE_OPT void Vtb_ofdm_compare___024root___nba_sequent__TOP__0(Vtb_ofdm_compare___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root___nba_sequent__TOP__0\n"); );
    // Init
    IData/*31:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__step__0__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__step__0__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__step__0__x;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__step__0__x = 0;
    IData/*31:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__step__1__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__step__1__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__step__1__x;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__step__1__x = 0;
    IData/*24:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__6__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__6__Vfuncout = 0;
    QData/*47:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__6__v;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__6__v = 0;
    IData/*24:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__7__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__7__Vfuncout = 0;
    QData/*47:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__7__v;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__7__v = 0;
    IData/*24:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__8__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__8__Vfuncout = 0;
    QData/*47:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__8__v;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__8__v = 0;
    IData/*31:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__8__sh;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__8__sh = 0;
    IData/*24:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__9__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__9__Vfuncout = 0;
    QData/*47:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__9__v;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__9__v = 0;
    IData/*31:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__9__sh;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__9__sh = 0;
    IData/*24:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__10__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__10__Vfuncout = 0;
    QData/*47:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__10__v;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__10__v = 0;
    IData/*31:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__10__sh;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__10__sh = 0;
    IData/*24:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__11__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__11__Vfuncout = 0;
    QData/*47:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__11__v;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__11__v = 0;
    IData/*31:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__11__sh;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__11__sh = 0;
    CData/*6:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bitrev__12__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bitrev__12__Vfuncout = 0;
    CData/*6:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bitrev__12__x;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bitrev__12__x = 0;
    IData/*23:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__sat24__13__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__sat24__13__Vfuncout = 0;
    QData/*47:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__sat24__13__v;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__sat24__13__v = 0;
    IData/*23:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__sat24__14__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__sat24__14__Vfuncout = 0;
    QData/*47:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__sat24__14__v;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__sat24__14__v = 0;
    IData/*16:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__fold__15__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__fold__15__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__fold__15__ph;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__fold__15__ph = 0;
    IData/*16:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__fold__16__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__fold__16__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__fold__16__ph;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__fold__16__ph = 0;
    IData/*16:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__17__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__17__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__17__i;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__17__i = 0;
    IData/*16:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__18__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__18__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__18__i;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__18__i = 0;
    IData/*16:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__19__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__19__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__19__i;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__19__i = 0;
    IData/*16:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__20__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__20__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__20__i;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__20__i = 0;
    IData/*16:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__21__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__21__Vfuncout = 0;
    IData/*23:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__21__x;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__21__x = 0;
    IData/*16:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__22__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__22__Vfuncout = 0;
    IData/*23:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__22__x;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__22__x = 0;
    IData/*31:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__23__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__23__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__23__c;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__23__c = 0;
    CData/*0:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__23__en;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__23__en = 0;
    IData/*31:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__24__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__24__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__24__c;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__24__c = 0;
    CData/*0:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__24__en;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__24__en = 0;
    IData/*31:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__25__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__25__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__25__c;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__25__c = 0;
    CData/*0:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__25__en;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__25__en = 0;
    IData/*31:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__26__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__26__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__26__c;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__26__c = 0;
    CData/*0:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__26__en;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__26__en = 0;
    CData/*2:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__rstate;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__rstate = 0;
    SData/*15:0*/ __Vdly__tb_ofdm_compare__DOT__tx_len;
    __Vdly__tb_ofdm_compare__DOT__tx_len = 0;
    CData/*2:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__tstate;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__tstate = 0;
    CData/*1:0*/ __Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem__v0;
    __Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem__v0 = 0;
    VlWide<3>/*79:0*/ __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem__v0;
    VL_ZERO_W(80, __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem__v0);
    CData/*0:0*/ __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem__v0;
    __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem__v0 = 0;
    CData/*0:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__done;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__done = 0;
    CData/*0:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__busy;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__busy = 0;
    SData/*11:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__idx;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__idx = 0;
    SData/*11:0*/ __Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__ref_bit_ram__DOT__mem__v0;
    __Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__ref_bit_ram__DOT__mem__v0 = 0;
    CData/*1:0*/ __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__ref_bit_ram__DOT__mem__v0;
    __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__ref_bit_ram__DOT__mem__v0 = 0;
    CData/*0:0*/ __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__ref_bit_ram__DOT__mem__v0;
    __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__ref_bit_ram__DOT__mem__v0 = 0;
    SData/*12:0*/ __Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__rx_ram__DOT__mem__v0;
    __Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__rx_ram__DOT__mem__v0 = 0;
    IData/*31:0*/ __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__rx_ram__DOT__mem__v0;
    __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__rx_ram__DOT__mem__v0 = 0;
    CData/*0:0*/ __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__rx_ram__DOT__mem__v0;
    __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__rx_ram__DOT__mem__v0 = 0;
    CData/*1:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state = 0;
    CData/*6:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__m;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__m = 0;
    CData/*4:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__n;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__n = 0;
    SData/*15:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__ptr;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__ptr = 0;
    CData/*2:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state = 0;
    CData/*6:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row = 0;
    CData/*4:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__col;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__col = 0;
    CData/*2:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state = 0;
    CData/*6:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row = 0;
    CData/*4:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__col;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__col = 0;
    CData/*2:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state = 0;
    CData/*6:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt = 0;
    CData/*6:0*/ __Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v0;
    __Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v0 = 0;
    QData/*47:0*/ __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v0;
    __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v0 = 0;
    CData/*0:0*/ __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v0;
    __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v0 = 0;
    CData/*0:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__scaling;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__scaling = 0;
    CData/*6:0*/ __Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v1;
    __Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v1 = 0;
    QData/*47:0*/ __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v1;
    __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v1 = 0;
    CData/*0:0*/ __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v1;
    __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v1 = 0;
    CData/*3:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__stage;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__stage = 0;
    CData/*6:0*/ __Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v2;
    __Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v2 = 0;
    QData/*47:0*/ __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v2;
    __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v2 = 0;
    CData/*0:0*/ __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v2;
    __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v2 = 0;
    CData/*6:0*/ __Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v3;
    __Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v3 = 0;
    QData/*47:0*/ __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v3;
    __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v3 = 0;
    CData/*0:0*/ __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v3;
    __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v3 = 0;
    CData/*2:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state = 0;
    CData/*6:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__row;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__row = 0;
    CData/*4:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__col;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__col = 0;
    CData/*1:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__tp;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__tp = 0;
    IData/*23:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hr;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hr = 0;
    IData/*23:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hi;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hi = 0;
    CData/*1:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__cn;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__cn = 0;
    CData/*3:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__v;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__v = 0;
    CData/*1:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__sn;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__sn = 0;
    SData/*11:0*/ __Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__grid_ram__DOT__mem__v0;
    __Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__grid_ram__DOT__mem__v0 = 0;
    QData/*47:0*/ __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__grid_ram__DOT__mem__v0;
    __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__grid_ram__DOT__mem__v0 = 0;
    CData/*0:0*/ __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__grid_ram__DOT__mem__v0;
    __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__grid_ram__DOT__mem__v0 = 0;
    CData/*1:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state = 0;
    CData/*4:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__n;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__n = 0;
    CData/*7:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j = 0;
    SData/*12:0*/ __Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__tx_ram__DOT__mem__v0;
    __Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__tx_ram__DOT__mem__v0 = 0;
    IData/*31:0*/ __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__tx_ram__DOT__mem__v0;
    __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__tx_ram__DOT__mem__v0 = 0;
    CData/*0:0*/ __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__tx_ram__DOT__mem__v0;
    __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__tx_ram__DOT__mem__v0 = 0;
    CData/*1:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__state;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__state = 0;
    SData/*11:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__idx;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__idx = 0;
    IData/*31:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__bits;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__bits = 0;
    IData/*31:0*/ __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__errors;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__errors = 0;
    IData/*31:0*/ __Vdly__tb_ofdm_compare__DOT__tx_cyc;
    __Vdly__tb_ofdm_compare__DOT__tx_cyc = 0;
    IData/*31:0*/ __Vdly__tb_ofdm_compare__DOT__rx_cyc;
    __Vdly__tb_ofdm_compare__DOT__rx_cyc = 0;
    IData/*31:0*/ __Vdly__tb_ofdm_compare__DOT__clip_tx;
    __Vdly__tb_ofdm_compare__DOT__clip_tx = 0;
    IData/*31:0*/ __Vdly__tb_ofdm_compare__DOT__clip_rx;
    __Vdly__tb_ofdm_compare__DOT__clip_rx = 0;
    // Body
    __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem__v0 = 0U;
    __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__rx_ram__DOT__mem__v0 = 0U;
    __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__ref_bit_ram__DOT__mem__v0 = 0U;
    __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__grid_ram__DOT__mem__v0 = 0U;
    __Vdly__tb_ofdm_compare__DOT__tx_cyc = vlSelf->tb_ofdm_compare__DOT__tx_cyc;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__ptr 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__ptr;
    __Vdly__tb_ofdm_compare__DOT__tx_len = vlSelf->tb_ofdm_compare__DOT__tx_len;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__idx 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__idx;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__n 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__n;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__m 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__m;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__busy 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__busy;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__done 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__done;
    __Vdly__tb_ofdm_compare__DOT__rx_cyc = vlSelf->tb_ofdm_compare__DOT__rx_cyc;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__errors 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__errors;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__bits 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__bits;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__n 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__n;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__idx 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__idx;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__state 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__state;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j;
    __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__tx_ram__DOT__mem__v0 = 0U;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__col 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__col;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__col 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__col;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__rstate 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__tstate 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__tstate;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__tp 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__tp;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__col 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__col;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__row 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__row;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hi 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hi;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hr 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hr;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__v 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__v;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__sn 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__sn;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__cn 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__cn;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__scaling 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__scaling;
    __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v0 = 0U;
    __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v1 = 0U;
    __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v2 = 0U;
    __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v3 = 0U;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt;
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__stage 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__stage;
    __Vdly__tb_ofdm_compare__DOT__clip_rx = vlSelf->tb_ofdm_compare__DOT__clip_rx;
    __Vdly__tb_ofdm_compare__DOT__clip_tx = vlSelf->tb_ofdm_compare__DOT__clip_tx;
    if (vlSelf->tb_ofdm_compare__DOT__csi_we) {
        __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem__v0[0U] 
            = vlSelf->tb_ofdm_compare__DOT____Vcellinp__dut__csi_wdata[0U];
        __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem__v0[1U] 
            = vlSelf->tb_ofdm_compare__DOT____Vcellinp__dut__csi_wdata[1U];
        __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem__v0[2U] 
            = vlSelf->tb_ofdm_compare__DOT____Vcellinp__dut__csi_wdata[2U];
        __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem__v0 = 1U;
        __Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem__v0 
            = vlSelf->tb_ofdm_compare__DOT__idx;
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__a_rdata[0U] 
            = vlSelf->tb_ofdm_compare__DOT____Vcellinp__dut__csi_wdata[0U];
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__a_rdata[1U] 
            = vlSelf->tb_ofdm_compare__DOT____Vcellinp__dut__csi_wdata[1U];
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__a_rdata[2U] 
            = vlSelf->tb_ofdm_compare__DOT____Vcellinp__dut__csi_wdata[2U];
    } else {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__a_rdata[0U] 
            = vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem
            [vlSelf->tb_ofdm_compare__DOT__idx][0U];
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__a_rdata[1U] 
            = vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem
            [vlSelf->tb_ofdm_compare__DOT__idx][1U];
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__a_rdata[2U] 
            = vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem
            [vlSelf->tb_ofdm_compare__DOT__idx][2U];
    }
    if (vlSelf->tb_ofdm_compare__DOT__rx_we) {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__rx_ram__DOT____Vlvbound_hdfb64e05__0 
            = vlSelf->tb_ofdm_compare__DOT____Vcellinp__dut__rxw_wdata;
        if ((0x121fU >= (IData)(vlSelf->tb_ofdm_compare__DOT__rx_addr))) {
            __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__rx_ram__DOT__mem__v0 
                = vlSelf->tb_ofdm_compare__DOT__dut__DOT__rx_ram__DOT____Vlvbound_hdfb64e05__0;
            __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__rx_ram__DOT__mem__v0 = 1U;
            __Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__rx_ram__DOT__mem__v0 
                = vlSelf->tb_ofdm_compare__DOT__rx_addr;
        }
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__rx_ram__DOT__a_rdata 
            = vlSelf->tb_ofdm_compare__DOT____Vcellinp__dut__rxw_wdata;
    } else {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__rx_ram__DOT__a_rdata 
            = ((0x121fU >= (IData)(vlSelf->tb_ofdm_compare__DOT__rx_addr))
                ? vlSelf->tb_ofdm_compare__DOT__dut__DOT__rx_ram__DOT__mem
               [vlSelf->tb_ofdm_compare__DOT__rx_addr]
                : 0U);
    }
    if (vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__ref_bit_ram__a_we) {
        __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__ref_bit_ram__DOT__mem__v0 
            = vlSelf->tb_ofdm_compare__DOT__dut__DOT__prbs_data;
        __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__ref_bit_ram__DOT__mem__v0 = 1U;
        __Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__ref_bit_ram__DOT__mem__v0 
            = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__idx;
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__ref_bit_ram__DOT__a_rdata 
            = vlSelf->tb_ofdm_compare__DOT__dut__DOT__prbs_data;
    } else {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__ref_bit_ram__DOT__a_rdata 
            = vlSelf->tb_ofdm_compare__DOT__dut__DOT__ref_bit_ram__DOT__mem
            [vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__idx];
    }
    if (((IData)(vlSelf->tb_ofdm_compare__DOT__rst) 
         | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__go_tx))) {
        __Vdly__tb_ofdm_compare__DOT__tx_cyc = 0U;
        __Vdly__tb_ofdm_compare__DOT__tx_len = 0U;
        __Vdly__tb_ofdm_compare__DOT__rx_cyc = 0U;
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__bits = 0U;
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__errors = 0U;
        __Vdly__tb_ofdm_compare__DOT__clip_rx = 0U;
        __Vdly__tb_ofdm_compare__DOT__clip_tx = 0U;
    } else {
        __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__23__en 
            = (0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tstate));
        __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__23__c 
            = vlSelf->tb_ofdm_compare__DOT__tx_cyc;
        __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__23__Vfuncout 
            = (((IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__23__en) 
                & (0xffffffffU != __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__23__c))
                ? ((IData)(1U) + __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__23__c)
                : __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__23__c);
        __Vdly__tb_ofdm_compare__DOT__tx_cyc = __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__23__Vfuncout;
        if (vlSelf->tb_ofdm_compare__DOT__dut__DOT__q_valid) {
            __Vdly__tb_ofdm_compare__DOT__tx_len = 
                (0xffffU & ((IData)(1U) + (IData)(vlSelf->tb_ofdm_compare__DOT__tx_len)));
        }
        __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__24__en 
            = (0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate));
        __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__24__c 
            = vlSelf->tb_ofdm_compare__DOT__rx_cyc;
        __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__24__Vfuncout 
            = (((IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__24__en) 
                & (0xffffffffU != __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__24__c))
                ? ((IData)(1U) + __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__24__c)
                : __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__24__c);
        __Vdly__tb_ofdm_compare__DOT__rx_cyc = __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__24__Vfuncout;
        if (vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__pending) {
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__bits 
                = ((0xfffffffdU < vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__bits)
                    ? 0xffffffffU : ((IData)(2U) + vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__bits));
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__errors 
                = ((vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__errors 
                    > ((IData)(0xffffffffU) - (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__wrong)))
                    ? 0xffffffffU : (vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__errors 
                                     + (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__wrong)));
        }
        __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__26__en 
            = ((0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate)) 
               & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__fft_sat));
        __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__26__c 
            = vlSelf->tb_ofdm_compare__DOT__clip_rx;
        __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__26__Vfuncout 
            = (((IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__26__en) 
                & (0xffffffffU != __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__26__c))
                ? ((IData)(1U) + __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__26__c)
                : __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__26__c);
        __Vdly__tb_ofdm_compare__DOT__clip_rx = __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__26__Vfuncout;
        __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__25__en 
            = ((0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tstate)) 
               & ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__q_clip) 
                  | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__fft_sat)));
        __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__25__c 
            = vlSelf->tb_ofdm_compare__DOT__clip_tx;
        __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__25__Vfuncout 
            = (((IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__25__en) 
                & (0xffffffffU != __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__25__c))
                ? ((IData)(1U) + __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__25__c)
                : __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__25__c);
        __Vdly__tb_ofdm_compare__DOT__clip_tx = __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_perf__DOT__bump__25__Vfuncout;
    }
    if (vlSelf->tb_ofdm_compare__DOT__dut__DOT__q_valid) {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__tx_ram__DOT____Vlvbound_hf6a64b4b__0 
            = vlSelf->tb_ofdm_compare__DOT__dut__DOT__q_data;
        if ((0x11ffU >= (0x1fffU & (IData)(vlSelf->tb_ofdm_compare__DOT__tx_len)))) {
            __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__tx_ram__DOT__mem__v0 
                = vlSelf->tb_ofdm_compare__DOT__dut__DOT__tx_ram__DOT____Vlvbound_hf6a64b4b__0;
            __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__tx_ram__DOT__mem__v0 = 1U;
            __Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__tx_ram__DOT__mem__v0 
                = (0x1fffU & (IData)(vlSelf->tb_ofdm_compare__DOT__tx_len));
        }
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__tx_ram__DOT__a_rdata 
            = vlSelf->tb_ofdm_compare__DOT__dut__DOT__q_data;
    } else {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__tx_ram__DOT__a_rdata 
            = ((0x11ffU >= (0x1fffU & (IData)(vlSelf->tb_ofdm_compare__DOT__tx_len)))
                ? vlSelf->tb_ofdm_compare__DOT__dut__DOT__tx_ram__DOT__mem
               [(0x1fffU & (IData)(vlSelf->tb_ofdm_compare__DOT__tx_len))]
                : 0U);
    }
    vlSelf->tb_ofdm_compare__DOT__txr_rdata = ((0x11ffU 
                                                >= (IData)(vlSelf->tb_ofdm_compare__DOT__tx_addr))
                                                ? vlSelf->tb_ofdm_compare__DOT__dut__DOT__tx_ram__DOT__mem
                                               [vlSelf->tb_ofdm_compare__DOT__tx_addr]
                                                : 0U);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__ref_rdata 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__ref_bit_ram__DOT__mem
        [vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__idx];
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__rx_rdata 
        = ((0x121fU >= (0x1fffU & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__ptr)))
            ? vlSelf->tb_ofdm_compare__DOT__dut__DOT__rx_ram__DOT__mem
           [(0x1fffU & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__ptr))]
            : 0U);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__map_valid 
        = ((1U & (~ (IData)(vlSelf->tb_ofdm_compare__DOT__rst))) 
           && (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__ref_bit_ram__a_we));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__cb 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__c0;
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__cp 
        = (0x1fffffffU & ((0x1fffffffU & (vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__c0 
                                          - vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__c1)) 
                          * (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__cf)));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__sb 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__s0;
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__sp 
        = (0x1fffffffU & ((0x1fffffffU & (vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__s0 
                                          - vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__s1)) 
                          * (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__sf)));
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__done = 0U;
    if ((1U & (~ ((IData)(vlSelf->tb_ofdm_compare__DOT__rst) 
                  | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__go_tx))))) {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__got 
            = ((2U & ((IData)((vlSelf->tb_ofdm_compare__DOT__dut__DOT__grid_b 
                               >> 0x2fU)) << 1U)) | 
               (1U & (IData)((vlSelf->tb_ofdm_compare__DOT__dut__DOT__grid_b 
                              >> 0x17U))));
    }
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__sn 
        = ((2U & ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__sn) 
                  << 1U)) | (1U & (((vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__ph 
                                     - (IData)(0x40000000U)) 
                                    >> 0x1fU) ^ ((vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__ph 
                                                  - (IData)(0x40000000U)) 
                                                 >> 0x1eU))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_sin 
        = (0x3ffffU & ((2U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__sn))
                        ? (- vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__sv)
                        : vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__sv));
    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__cn 
        = ((2U & ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__cn) 
                  << 1U)) | (1U & VL_REDXOR_32((0xc0000000U 
                                                & vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__ph))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_cos 
        = (0x3ffffU & ((2U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__cn))
                        ? (- vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__cv)
                        : vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__cv));
    vlSelf->tb_ofdm_compare__DOT__tx_cyc = __Vdly__tb_ofdm_compare__DOT__tx_cyc;
    if (vlSelf->tb_ofdm_compare__DOT__rst) {
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state = 0U;
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__m = 0U;
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__n = 0U;
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__m 
            = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__m;
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__n 
            = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__n;
        vlSelf->tb_ofdm_compare__DOT__rx_cyc = __Vdly__tb_ofdm_compare__DOT__rx_cyc;
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__bits 
            = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__bits;
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__errors 
            = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__errors;
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__state = 0U;
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__idx = 0U;
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state = 0U;
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__n = 0U;
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j = 0U;
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state = 0U;
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row = 0U;
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__col = 0U;
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__col 
            = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__col;
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row 
            = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row;
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state = 0U;
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row = 0U;
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__col = 0U;
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__col 
            = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__col;
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row 
            = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row;
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__rstate = 0U;
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state 
            = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state;
        vlSelf->tb_ofdm_compare__DOT__clip_rx = __Vdly__tb_ofdm_compare__DOT__clip_rx;
        vlSelf->tb_ofdm_compare__DOT__clip_tx = __Vdly__tb_ofdm_compare__DOT__clip_tx;
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__tstate = 0U;
    } else {
        if ((0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state))) {
            if (vlSelf->tb_ofdm_compare__DOT__dut__DOT__go_rx) {
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__m = 0U;
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__n = 0U;
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__ptr 
                    = (0xffffU & ((IData)(0x10U) + vlSelf->tb_ofdm_compare__DOT__offset));
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state = 1U;
            }
        } else if ((1U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state))) {
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state = 2U;
        } else if ((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state))) {
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state = 1U;
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__m 
                = (0x7fU & ((IData)(1U) + (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__m)));
            if ((0x7fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__m))) {
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__ptr 
                    = (0xffffU & ((IData)(0x11U) + (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__ptr)));
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__n 
                    = (0x1fU & ((IData)(1U) + (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__n)));
                if ((0x1fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__n))) {
                    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state = 3U;
                }
            } else {
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__ptr 
                    = (0xffffU & ((IData)(1U) + (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__ptr)));
            }
        } else {
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state = 0U;
        }
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__m 
            = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__m;
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__n 
            = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__n;
        vlSelf->tb_ofdm_compare__DOT__rx_cyc = __Vdly__tb_ofdm_compare__DOT__rx_cyc;
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__bits 
            = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__bits;
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__errors 
            = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__errors;
        if ((0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__state))) {
            if ((((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT____VdfgTmp_h833f2c5f__0) 
                  & (0U == (3U & vlSelf->tb_ofdm_compare__DOT__mode))) 
                 | ((3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate)) 
                    & (6U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state))))) {
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__idx = 0U;
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__state = 1U;
            }
        } else if ((1U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__state))) {
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__state = 2U;
        } else if ((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__state))) {
            if ((0xfffU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__idx))) {
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__state = 3U;
            } else {
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__idx 
                    = (0xfffU & ((IData)(1U) + (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__idx)));
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__state = 1U;
            }
        } else {
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__state = 0U;
        }
        if ((0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state))) {
            if (((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tstate)) 
                 & (4U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state)))) {
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__n = 0U;
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j = 0U;
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state = 1U;
            }
        } else if ((1U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state))) {
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state = 2U;
        } else if ((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state))) {
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state = 1U;
            if (vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__last_j) {
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__n 
                    = (0x1fU & ((IData)(1U) + (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__n)));
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j = 0U;
                if ((0x1fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__n))) {
                    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state = 3U;
                }
            } else {
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j 
                    = (0xffU & ((IData)(1U) + (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j)));
            }
        } else {
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state = 0U;
        }
        if ((4U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state))) {
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state = 0U;
        } else if ((2U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state))) {
            if ((1U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state))) {
                if (vlSelf->tb_ofdm_compare__DOT__dut__DOT__t_sv) {
                    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row 
                        = (0x7fU & ((IData)(1U) + (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row)));
                    if ((0x7fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row))) {
                        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__col 
                            = (0x1fU & ((IData)(1U) 
                                        + (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__col)));
                        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state 
                            = ((0x1fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__col))
                                ? 4U : 1U);
                    }
                }
            } else if (((0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate)) 
                        & (0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state)))) {
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row 
                    = (0x7fU & ((IData)(1U) + (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row)));
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state 
                    = ((0x7fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row))
                        ? 3U : 1U);
            }
        } else if ((1U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state))) {
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state = 2U;
        } else if (vlSelf->tb_ofdm_compare__DOT__dut__DOT__fill_done) {
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row = 0U;
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__col = 0U;
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state = 1U;
        }
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__col 
            = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__col;
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row 
            = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row;
        if ((4U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state))) {
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state = 0U;
        } else if ((2U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state))) {
            if ((1U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state))) {
                if (vlSelf->tb_ofdm_compare__DOT__dut__DOT__r_sv) {
                    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row 
                        = (0x7fU & ((IData)(1U) + (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row)));
                    if ((0x7fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row))) {
                        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__col 
                            = (0x1fU & ((IData)(1U) 
                                        + (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__col)));
                        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state 
                            = ((0x1fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__col))
                                ? 4U : 1U);
                    }
                }
            } else if (((0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state)) 
                        & (0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate)))) {
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row 
                    = (0x7fU & ((IData)(1U) + (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row)));
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state 
                    = ((0x7fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row))
                        ? 3U : 1U);
            }
        } else if ((1U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state))) {
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state = 2U;
        } else if (((1U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate)) 
                    & (3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state)))) {
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row = 0U;
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__col = 0U;
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state = 1U;
        }
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__col 
            = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__col;
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row 
            = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row;
        if ((4U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))) {
            if ((2U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))) {
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__rstate = 0U;
            } else if ((1U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))) {
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__rstate = 0U;
            } else if ((3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__state))) {
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__rstate = 5U;
            }
        } else if ((2U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))) {
            if ((1U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))) {
                if ((6U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state))) {
                    __Vdly__tb_ofdm_compare__DOT__dut__DOT__rstate = 4U;
                }
            } else if ((4U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state))) {
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__rstate 
                    = ((1U == (3U & vlSelf->tb_ofdm_compare__DOT__mode))
                        ? 3U : 4U);
            }
        } else if ((1U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))) {
            if ((3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state))) {
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__rstate = 2U;
            }
        } else if (vlSelf->tb_ofdm_compare__DOT__dut__DOT__go_rx) {
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__rstate = 1U;
        }
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state 
            = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state;
        vlSelf->tb_ofdm_compare__DOT__clip_rx = __Vdly__tb_ofdm_compare__DOT__clip_rx;
        vlSelf->tb_ofdm_compare__DOT__clip_tx = __Vdly__tb_ofdm_compare__DOT__clip_tx;
        if ((4U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tstate))) {
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__tstate = 0U;
        } else if ((2U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tstate))) {
            if ((1U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tstate))) {
                if (((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__q_valid) 
                     & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__q_eof))) {
                    __Vdly__tb_ofdm_compare__DOT__dut__DOT__tstate = 4U;
                }
            } else if ((4U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state))) {
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__tstate = 3U;
            }
        } else if ((1U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tstate))) {
            if (vlSelf->tb_ofdm_compare__DOT__dut__DOT__fill_done) {
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__tstate = 2U;
            }
        } else if (vlSelf->tb_ofdm_compare__DOT__dut__DOT__go_tx) {
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__tstate = 1U;
        }
    }
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__tstate 
        = __Vdly__tb_ofdm_compare__DOT__dut__DOT__tstate;
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__ptr 
        = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__ptr;
    if (__Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__rx_ram__DOT__mem__v0) {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__rx_ram__DOT__mem[__Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__rx_ram__DOT__mem__v0] 
            = __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__rx_ram__DOT__mem__v0;
    }
    if (__Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__ref_bit_ram__DOT__mem__v0) {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__ref_bit_ram__DOT__mem[__Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__ref_bit_ram__DOT__mem__v0] 
            = __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__ref_bit_ram__DOT__mem__v0;
    }
    if ((1U & (~ (IData)(vlSelf->tb_ofdm_compare__DOT__rst)))) {
        if ((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state))) {
            vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__m_sof 
                = ((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state)) 
                   & ((0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__n)) 
                      & (0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j))));
        }
        if (vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__ref_bit_ram__a_we) {
            vlSelf->tb_ofdm_compare__DOT__dut__DOT__map_data 
                = (((QData)((IData)(((2U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__prbs_data))
                                      ? 0xfe0000U : 0x20000U))) 
                    << 0x18U) | (QData)((IData)(((1U 
                                                  & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__prbs_data))
                                                  ? 0xfe0000U
                                                  : 0x20000U))));
            vlSelf->tb_ofdm_compare__DOT__dut__DOT__map_index 
                = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__idx;
        }
    }
    if (vlSelf->tb_ofdm_compare__DOT__rst) {
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__v = 0U;
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__busy = 0U;
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__idx = 0U;
    } else {
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__v 
            = ((0xeU & ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__v) 
                        << 1U)) | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_en));
        if (vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__done) {
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__busy = 0U;
        } else if (((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__go_tx) 
                    & (~ (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__busy)))) {
            vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__s 
                = vlSelf->tb_ofdm_compare__DOT__seed;
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__idx = 0U;
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__busy = 1U;
        } else if (vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__ref_bit_ram__a_we) {
            __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__step__1__x 
                = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__s1;
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__idx 
                = (0xfffU & ((IData)(1U) + (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__idx)));
            __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__step__1__Vfuncout 
                = (VL_SHIFTR_III(32,32,32, __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__step__1__x, 1U) 
                   ^ ((1U & __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__step__1__x)
                       ? 0x80200003U : 0U));
            vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__s 
                = __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__step__1__Vfuncout;
            if ((0xfffU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__idx))) {
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__done = 1U;
            }
        }
    }
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__idx 
        = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__idx;
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__done 
        = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__done;
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__busy 
        = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__busy;
    vlSelf->tb_ofdm_compare__DOT__tx_len = __Vdly__tb_ofdm_compare__DOT__tx_len;
    if (__Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__tx_ram__DOT__mem__v0) {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__tx_ram__DOT__mem[__Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__tx_ram__DOT__mem__v0] 
            = __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__tx_ram__DOT__mem__v0;
    }
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__sn 
        = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__sn;
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__cn 
        = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__cn;
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__pending 
        = ((1U & (~ ((IData)(vlSelf->tb_ofdm_compare__DOT__rst) 
                     | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__go_tx)))) 
           && (2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__state)));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__q_clip = 0U;
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__fft_sat = 0U;
    if ((1U & (~ (IData)(vlSelf->tb_ofdm_compare__DOT__rst)))) {
        if ((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state))) {
            vlSelf->tb_ofdm_compare__DOT__dut__DOT__q_eof 
                = ((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state)) 
                   & ((0x1fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__n)) 
                      & (0x8fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j))));
            vlSelf->tb_ofdm_compare__DOT__dut__DOT__q_clip 
                = (1U & ((vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__i 
                          | vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q) 
                         >> 0x10U));
        }
    }
    if (vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__grid_ram__a_we) {
        __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__grid_ram__DOT__mem__v0 
            = vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__grid_ram__a_wdata;
        __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__grid_ram__DOT__mem__v0 = 1U;
        __Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__grid_ram__DOT__mem__v0 
            = vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__grid_ram__a_addr;
    }
    if (vlSelf->tb_ofdm_compare__DOT__rst) {
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state = 0U;
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt = 0U;
    } else if ((4U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state))) {
        if ((2U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state))) {
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state = 0U;
        } else if ((1U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state))) {
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state = 0U;
        } else if (((0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))
                     ? (3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state))
                     : (3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state)))) {
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt 
                = (0x7fU & ((IData)(1U) + (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt)));
            if (vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__last_word) {
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state = 0U;
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt = 0U;
            }
        }
    } else if ((2U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state))) {
        if ((1U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state))) {
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state = 1U;
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt 
                = (0x7fU & ((IData)(1U) + (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt)));
            if (vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__scaling) {
                __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v0 
                    = (((QData)((IData)((0xffffffU 
                                         & vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ti))) 
                        << 0x18U) | (QData)((IData)(
                                                    (0xffffffU 
                                                     & vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__tr))));
                __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v0 = 1U;
                __Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v0 
                    = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ia;
                vlSelf->tb_ofdm_compare__DOT__dut__DOT__fft_sat 
                    = (1U & ((vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__tr 
                              | vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ti) 
                             >> 0x18U));
                if (vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__last_word) {
                    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__scaling = 0U;
                    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt = 0U;
                }
            } else {
                __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v1 
                    = (((QData)((IData)((0xffffffU 
                                         & vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__xi))) 
                        << 0x18U) | (QData)((IData)(
                                                    (0xffffffU 
                                                     & vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__xr))));
                __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v1 = 1U;
                __Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v1 
                    = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ia;
                vlSelf->tb_ofdm_compare__DOT__dut__DOT__fft_sat 
                    = (1U & ((((((vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__tr 
                                  | vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ti) 
                                 | vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__xr) 
                                | vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__xi) 
                               | vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__yr) 
                              | vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__yi) 
                             >> 0x18U));
                if (vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__last_bfly) {
                    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__stage 
                        = (0xfU & ((IData)(1U) + (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__stage)));
                    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt = 0U;
                    if ((6U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__stage))) {
                        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state = 4U;
                    }
                }
                __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v2 
                    = (((QData)((IData)((0xffffffU 
                                         & vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__yi))) 
                        << 0x18U) | (QData)((IData)(
                                                    (0xffffffU 
                                                     & vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__yr))));
                __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v2 = 1U;
                __Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v2 
                    = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ib;
            }
        } else {
            vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__p_rr 
                = (0x3ffffffffffULL & VL_MULS_QQQ(42, 
                                                  (0x3ffffffffffULL 
                                                   & VL_EXTENDS_QI(42,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__br)), 
                                                  (0x3ffffffffffULL 
                                                   & VL_EXTENDS_QI(42,18, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__wr))));
            vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__p_ii 
                = (0x3ffffffffffULL & VL_MULS_QQQ(42, 
                                                  (0x3ffffffffffULL 
                                                   & VL_EXTENDS_QI(42,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bi)), 
                                                  (0x3ffffffffffULL 
                                                   & VL_EXTENDS_QI(42,18, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__wi))));
            vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__p_ri 
                = (0x3ffffffffffULL & VL_MULS_QQQ(42, 
                                                  (0x3ffffffffffULL 
                                                   & VL_EXTENDS_QI(42,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__br)), 
                                                  (0x3ffffffffffULL 
                                                   & VL_EXTENDS_QI(42,18, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__wi))));
            vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__p_ir 
                = (0x3ffffffffffULL & VL_MULS_QQQ(42, 
                                                  (0x3ffffffffffULL 
                                                   & VL_EXTENDS_QI(42,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bi)), 
                                                  (0x3ffffffffffULL 
                                                   & VL_EXTENDS_QI(42,18, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__wr))));
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state = 3U;
        }
    } else if ((1U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state))) {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ai 
            = (0xffffffU & (IData)((vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem
                                    [vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ia] 
                                    >> 0x18U)));
        if (vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__scaling) {
            vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__wr = 0xb505U;
            vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__wi = 0U;
        } else {
            vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__wr 
                = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cos_k;
            vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__wi 
                = (0x3ffffU & ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__inv)
                                ? vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__sin_k
                                : (- vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__sin_k)));
        }
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state = 2U;
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ar 
            = (0xffffffU & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem
                                   [vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ia]));
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bi 
            = (0xffffffU & (IData)((vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem
                                    [vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ib] 
                                    >> 0x18U)));
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__br 
            = (0xffffffU & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem
                                   [vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ib]));
    } else if (((0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))
                 ? (2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state))
                 : (2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state)))) {
        if (vlSelf->tb_ofdm_compare__DOT__dut__DOT__f_ssof) {
            vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__inv 
                = (0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate));
        }
        __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v3 
            = vlSelf->tb_ofdm_compare__DOT__dut__DOT__grid_a;
        __Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v3 = 1U;
        __Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v3 
            = ([&]() {
                __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bitrev__12__x 
                    = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__widx;
                vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT____Vlvbound_hc696a0b9__0 
                    = (1U & ((IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bitrev__12__x) 
                             >> 6U));
                __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bitrev__12__Vfuncout 
                    = ((0x7eU & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bitrev__12__Vfuncout)) 
                       | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT____Vlvbound_hc696a0b9__0));
                vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT____Vlvbound_hc696a0b9__0 
                    = (1U & ((IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bitrev__12__x) 
                             >> 5U));
                __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bitrev__12__Vfuncout 
                    = ((0x7dU & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bitrev__12__Vfuncout)) 
                       | ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT____Vlvbound_hc696a0b9__0) 
                          << 1U));
                vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT____Vlvbound_hc696a0b9__0 
                    = (1U & ((IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bitrev__12__x) 
                             >> 4U));
                __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bitrev__12__Vfuncout 
                    = ((0x7bU & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bitrev__12__Vfuncout)) 
                       | ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT____Vlvbound_hc696a0b9__0) 
                          << 2U));
                vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT____Vlvbound_hc696a0b9__0 
                    = (1U & ((IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bitrev__12__x) 
                             >> 3U));
                __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bitrev__12__Vfuncout 
                    = ((0x77U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bitrev__12__Vfuncout)) 
                       | ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT____Vlvbound_hc696a0b9__0) 
                          << 3U));
                vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT____Vlvbound_hc696a0b9__0 
                    = (1U & ((IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bitrev__12__x) 
                             >> 2U));
                __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bitrev__12__Vfuncout 
                    = ((0x6fU & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bitrev__12__Vfuncout)) 
                       | ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT____Vlvbound_hc696a0b9__0) 
                          << 4U));
                vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT____Vlvbound_hc696a0b9__0 
                    = (1U & ((IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bitrev__12__x) 
                             >> 1U));
                __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bitrev__12__Vfuncout 
                    = ((0x5fU & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bitrev__12__Vfuncout)) 
                       | ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT____Vlvbound_hc696a0b9__0) 
                          << 5U));
                vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT____Vlvbound_hc696a0b9__0 
                    = (1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bitrev__12__x));
                __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bitrev__12__Vfuncout 
                    = ((0x3fU & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bitrev__12__Vfuncout)) 
                       | ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT____Vlvbound_hc696a0b9__0) 
                          << 6U));
                vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bitrev__Vstatic__i = 7U;
            }(), (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bitrev__12__Vfuncout));
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt 
            = (0x7fU & ((IData)(1U) + (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__widx)));
        if ((0x7fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__widx))) {
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__stage = 0U;
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state = 1U;
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt = 0U;
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__scaling = 1U;
        }
    }
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__grid_a 
        = ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__grid_ram__a_we)
            ? vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__grid_ram__a_wdata
            : vlSelf->tb_ofdm_compare__DOT__dut__DOT__grid_ram__DOT__mem
           [vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__grid_ram__a_addr]);
    if ((1U & (~ (IData)(vlSelf->tb_ofdm_compare__DOT__rst)))) {
        if ((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state))) {
            vlSelf->tb_ofdm_compare__DOT__dut__DOT__q_data 
                = ((vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q 
                    << 0x10U) | (0xffffU & vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__i));
        }
    }
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__fill_done 
        = ((1U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tstate)) 
           & ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__map_valid) 
              & (0xfffU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__map_index))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__cv 
        = (0x1ffffU & (vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__cb 
                       - (0x1ffffU & (((IData)(0x800U) 
                                       + vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__cp) 
                                      >> 0xcU))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__cf 
        = (0xfffU & vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__rc);
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__17__i 
        = (0x1fU & (vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__rc 
                    >> 0xcU));
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__17__Vfuncout 
        = ((0x10U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__17__i))
            ? 0U : ((8U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__17__i))
                     ? ((4U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__17__i))
                         ? ((2U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__17__i))
                             ? ((1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__17__i))
                                 ? 0x1918U : 0x31f1U)
                             : ((1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__17__i))
                                 ? 0x4a50U : 0x61f8U))
                         : ((2U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__17__i))
                             ? ((1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__17__i))
                                 ? 0x78adU : 0x8e3aU)
                             : ((1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__17__i))
                                 ? 0xa268U : 0xb505U)))
                     : ((4U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__17__i))
                         ? ((2U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__17__i))
                             ? ((1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__17__i))
                                 ? 0xc5e4U : 0xd4dbU)
                             : ((1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__17__i))
                                 ? 0xe1c6U : 0xec83U))
                         : ((2U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__17__i))
                             ? ((1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__17__i))
                                 ? 0xf4faU : 0xfb15U)
                             : ((1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__17__i))
                                 ? 0xfec4U : 0x10000U)))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__c0 
        = __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__17__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__18__i 
        = (0x1fU & ((IData)(1U) + (vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__rc 
                                   >> 0xcU)));
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__18__Vfuncout 
        = ((0x10U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__18__i))
            ? 0U : ((8U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__18__i))
                     ? ((4U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__18__i))
                         ? ((2U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__18__i))
                             ? ((1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__18__i))
                                 ? 0x1918U : 0x31f1U)
                             : ((1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__18__i))
                                 ? 0x4a50U : 0x61f8U))
                         : ((2U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__18__i))
                             ? ((1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__18__i))
                                 ? 0x78adU : 0x8e3aU)
                             : ((1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__18__i))
                                 ? 0xa268U : 0xb505U)))
                     : ((4U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__18__i))
                         ? ((2U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__18__i))
                             ? ((1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__18__i))
                                 ? 0xc5e4U : 0xd4dbU)
                             : ((1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__18__i))
                                 ? 0xe1c6U : 0xec83U))
                         : ((2U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__18__i))
                             ? ((1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__18__i))
                                 ? 0xf4faU : 0xfb15U)
                             : ((1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__18__i))
                                 ? 0xfec4U : 0x10000U)))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__c1 
        = __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__18__Vfuncout;
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__sv 
        = (0x1ffffU & (vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__sb 
                       - (0x1ffffU & (((IData)(0x800U) 
                                       + vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__sp) 
                                      >> 0xcU))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__sf 
        = (0xfffU & vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__rs);
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__19__i 
        = (0x1fU & (vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__rs 
                    >> 0xcU));
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__19__Vfuncout 
        = ((0x10U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__19__i))
            ? 0U : ((8U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__19__i))
                     ? ((4U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__19__i))
                         ? ((2U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__19__i))
                             ? ((1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__19__i))
                                 ? 0x1918U : 0x31f1U)
                             : ((1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__19__i))
                                 ? 0x4a50U : 0x61f8U))
                         : ((2U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__19__i))
                             ? ((1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__19__i))
                                 ? 0x78adU : 0x8e3aU)
                             : ((1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__19__i))
                                 ? 0xa268U : 0xb505U)))
                     : ((4U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__19__i))
                         ? ((2U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__19__i))
                             ? ((1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__19__i))
                                 ? 0xc5e4U : 0xd4dbU)
                             : ((1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__19__i))
                                 ? 0xe1c6U : 0xec83U))
                         : ((2U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__19__i))
                             ? ((1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__19__i))
                                 ? 0xf4faU : 0xfb15U)
                             : ((1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__19__i))
                                 ? 0xfec4U : 0x10000U)))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__s0 
        = __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__19__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__20__i 
        = (0x1fU & ((IData)(1U) + (vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__rs 
                                   >> 0xcU)));
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__20__Vfuncout 
        = ((0x10U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__20__i))
            ? 0U : ((8U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__20__i))
                     ? ((4U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__20__i))
                         ? ((2U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__20__i))
                             ? ((1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__20__i))
                                 ? 0x1918U : 0x31f1U)
                             : ((1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__20__i))
                                 ? 0x4a50U : 0x61f8U))
                         : ((2U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__20__i))
                             ? ((1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__20__i))
                                 ? 0x78adU : 0x8e3aU)
                             : ((1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__20__i))
                                 ? 0xa268U : 0xb505U)))
                     : ((4U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__20__i))
                         ? ((2U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__20__i))
                             ? ((1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__20__i))
                                 ? 0xc5e4U : 0xd4dbU)
                             : ((1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__20__i))
                                 ? 0xe1c6U : 0xec83U))
                         : ((2U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__20__i))
                             ? ((1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__20__i))
                                 ? 0xf4faU : 0xfb15U)
                             : ((1U & (IData)(__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__20__i))
                                 ? 0xfec4U : 0x10000U)))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__s1 
        = __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__tab__20__Vfuncout;
    vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__ref_bit_ram__a_we 
        = ((~ (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__done)) 
           & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__busy));
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__step__0__x 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__s;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__step__0__Vfuncout 
        = (VL_SHIFTR_III(32,32,32, __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__step__0__x, 1U) 
           ^ ((1U & __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__step__0__x)
               ? 0x80200003U : 0U));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__s1 
        = __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__step__0__Vfuncout;
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__q_valid 
        = ((1U & (~ (IData)(vlSelf->tb_ofdm_compare__DOT__rst))) 
           && (2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state)));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__diff 
        = ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__ref_rdata) 
           ^ (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__got));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__ph 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_ph;
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__state 
        = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__state;
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__scaling 
        = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__scaling;
    if (__Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v0) {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem[__Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v0] 
            = __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v0;
    }
    if (__Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v1) {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem[__Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v1] 
            = __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v1;
    }
    if (__Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v2) {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem[__Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v2] 
            = __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v2;
    }
    if (__Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v3) {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem[__Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v3] 
            = __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem__v3;
    }
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state 
        = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state;
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state 
        = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state;
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state 
        = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state;
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt 
        = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt;
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__stage 
        = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__stage;
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__prbs_data 
        = ((2U & (vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__s1 
                  << 1U)) | (1U & vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__s));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state 
        = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state;
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__wrong 
        = (3U & ((1U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__diff)) 
                 + VL_SHIFTR_III(2,2,32, (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__diff), 1U)));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__last_word 
        = (0x7fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__last_bfly 
        = (0x3fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt));
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__6__v 
        = (0xffffffffffffULL & (VL_EXTENDS_QQ(48,42, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__p_rr) 
                                - VL_EXTENDS_QQ(48,42, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__p_ii)));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q 
        = (0xffffffffffffULL & VL_SHIFTRS_QQI(48,48,32, __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__6__v, 0x10U));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__half 
        = (1U & (IData)((__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__6__v 
                         >> 0xfU)));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__rest 
        = (0U != (0x7fffULL & __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__6__v));
    if (((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__half) 
         & ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__rest) 
            | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)))) {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q 
            = (0xffffffffffffULL & (1ULL + vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q));
    }
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__6__Vfuncout 
        = (VL_LTS_IQQ(48, 0x7fffffULL, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)
            ? 0x17fffffU : (VL_GTS_IQQ(48, 0xffffff800000ULL, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)
                             ? 0x1800000U : (0xffffffU 
                                             & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__tr 
        = __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__6__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__7__v 
        = (0xffffffffffffULL & (VL_EXTENDS_QQ(48,42, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__p_ri) 
                                + VL_EXTENDS_QQ(48,42, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__p_ir)));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q 
        = (0xffffffffffffULL & VL_SHIFTRS_QQI(48,48,32, __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__7__v, 0x10U));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__half 
        = (1U & (IData)((__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__7__v 
                         >> 0xfU)));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__rest 
        = (0U != (0x7fffULL & __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__7__v));
    if (((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__half) 
         & ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__rest) 
            | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)))) {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q 
            = (0xffffffffffffULL & (1ULL + vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q));
    }
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__7__Vfuncout 
        = (VL_LTS_IQQ(48, 0x7fffffULL, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)
            ? 0x17fffffU : (VL_GTS_IQQ(48, 0xffffff800000ULL, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)
                             ? 0x1800000U : (0xffffffU 
                                             & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ti 
        = __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__7__Vfuncout;
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__pos 
        = ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt) 
           & (((IData)(1U) << (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__stage)) 
              - (IData)(1U)));
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__fold__15__ph 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__ph;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__fold__15__Vfuncout 
        = (0x1ffffU & ((0x40000000U & __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__fold__15__ph)
                        ? ((IData)(0x10000U) - (0xffffU 
                                                & (__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__fold__15__ph 
                                                   >> 0xeU)))
                        : (0xffffU & (__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__fold__15__ph 
                                      >> 0xeU))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__rc 
        = __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__fold__15__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__fold__16__ph 
        = (vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__ph 
           - (IData)(0x40000000U));
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__fold__16__Vfuncout 
        = (0x1ffffU & ((0x40000000U & __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__fold__16__ph)
                        ? ((IData)(0x10000U) - (0xffffU 
                                                & (__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__fold__16__ph 
                                                   >> 0xeU)))
                        : (0xffffU & (__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__fold__16__ph 
                                      >> 0xeU))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__rs 
        = __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__fold__16__Vfuncout;
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__eq_we = 0U;
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_en = 0U;
    if (vlSelf->tb_ofdm_compare__DOT__rst) {
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state = 0U;
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__row = 0U;
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__col = 0U;
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__tp = 0U;
    } else if ((4U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state))) {
        if ((2U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state))) {
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state = 0U;
        } else if ((1U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state))) {
            vlSelf->tb_ofdm_compare__DOT__dut__DOT__eq_we = 1U;
            vlSelf->tb_ofdm_compare__DOT__dut__DOT__eq_waddr 
                = (((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__row) 
                    << 5U) | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__col));
            vlSelf->tb_ofdm_compare__DOT__dut__DOT__eq_wdata 
                = (((QData)((IData)(([&]() {
                                    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__sat24__13__v 
                                        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__x_im_p;
                                    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__sat24__Vstatic__s 
                                        = (0xffffffffffffULL 
                                           & VL_SHIFTRS_QQI(48,48,32, __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__sat24__13__v, 0xeU));
                                    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__sat24__13__Vfuncout 
                                        = (VL_LTS_IQQ(48, 0x7fffffULL, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__sat24__Vstatic__s)
                                            ? 0x7fffffU
                                            : (VL_GTS_IQQ(48, 0xffffff800000ULL, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__sat24__Vstatic__s)
                                                ? 0x800000U
                                                : (0xffffffU 
                                                   & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__sat24__Vstatic__s))));
                                }(), __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__sat24__13__Vfuncout))) 
                    << 0x18U) | (QData)((IData)(([&]() {
                                __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__sat24__14__v 
                                    = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__x_re_p;
                                vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__sat24__Vstatic__s 
                                    = (0xffffffffffffULL 
                                       & VL_SHIFTRS_QQI(48,48,32, __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__sat24__14__v, 0xeU));
                                __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__sat24__14__Vfuncout 
                                    = (VL_LTS_IQQ(48, 0x7fffffULL, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__sat24__Vstatic__s)
                                        ? 0x7fffffU
                                        : (VL_GTS_IQQ(48, 0xffffff800000ULL, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__sat24__Vstatic__s)
                                            ? 0x800000U
                                            : (0xffffffU 
                                               & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__sat24__Vstatic__s))));
                            }(), __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__sat24__14__Vfuncout))));
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__tp = 0U;
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hr = 0U;
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hi = 0U;
            if (((0x7fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__row)) 
                 & (0x1fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__col)))) {
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state = 6U;
            } else {
                if ((0x7fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__row))) {
                    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__col 
                        = (0x1fU & ((IData)(1U) + (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__col)));
                    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__row = 0U;
                } else {
                    __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__row 
                        = (0x7fU & ((IData)(1U) + (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__row)));
                }
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state = 1U;
            }
        } else if (((7U & ((IData)(1U) + (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__tp))) 
                    < (7U & vlSelf->tb_ofdm_compare__DOT__count))) {
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__tp 
                = (3U & ((IData)(1U) + (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__tp)));
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state = 1U;
        } else {
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state = 5U;
        }
    } else if ((2U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state))) {
        if ((1U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state))) {
            if ((8U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__v))) {
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hr 
                    = (0xffffffU & ((IData)((0xfffffffffULL 
                                             & VL_EXTENDS_QI(36,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hr))) 
                                    + (IData)((0xfffffffffULL 
                                               & VL_SHIFTRS_QQI(36,36,32, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__h_re_p, 0x10U)))));
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hi 
                    = (0xffffffU & ((IData)((0xfffffffffULL 
                                             & VL_EXTENDS_QI(36,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hi))) 
                                    + (IData)((0xfffffffffULL 
                                               & VL_SHIFTRS_QQI(36,36,32, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__h_im_p, 0x10U)))));
                __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state = 4U;
            }
        } else {
            if ((0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__tp))) {
                vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__yr 
                    = (0xffffffU & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__grid_b));
                vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__yi 
                    = (0xffffffU & (IData)((vlSelf->tb_ofdm_compare__DOT__dut__DOT__grid_b 
                                            >> 0x18U)));
            }
            vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__gi 
                = (vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_rdata[1U] 
                   >> 0x10U);
            vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__gq 
                = (0xffffU & vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_rdata[2U]);
            vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_ph 
                = (vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__ph_dopp 
                   - vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__ph_del);
            vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_en = 1U;
            __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state = 3U;
        }
    } else if ((1U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state))) {
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state = 2U;
    } else if (((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT____VdfgTmp_h833f2c5f__0) 
                & (1U == (3U & vlSelf->tb_ofdm_compare__DOT__mode)))) {
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__row = 0U;
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__col = 0U;
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__tp = 0U;
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hr = 0U;
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hi = 0U;
        __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state = 1U;
    }
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__8__sh 
        = (3U > (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__stage));
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__8__v 
        = (0xffffffffffffULL & (VL_EXTENDS_QI(48,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ar) 
                                + VL_EXTENDS_QI(48,24, 
                                                (0xffffffU 
                                                 & vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__tr))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q 
        = (0xffffffffffffULL & VL_SHIFTRS_QQI(48,48,32, __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__8__v, __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__8__sh));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__half 
        = ((0U != __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__8__sh) 
           & ((0x2fU >= (0x3fU & (__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__8__sh 
                                  - (IData)(1U)))) 
              && (1U & (IData)((__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__8__v 
                                >> (0x3fU & (__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__8__sh 
                                             - (IData)(1U))))))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__rest 
        = (VL_LTS_III(32, 1U, __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__8__sh) 
           & (0U != (__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__8__v 
                     & (VL_SHIFTL_QQI(48,48,32, 1ULL, 
                                      (__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__8__sh 
                                       - (IData)(1U))) 
                        - 1ULL))));
    if (((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__half) 
         & ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__rest) 
            | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)))) {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q 
            = (0xffffffffffffULL & (1ULL + vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q));
    }
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__8__Vfuncout 
        = (VL_LTS_IQQ(48, 0x7fffffULL, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)
            ? 0x17fffffU : (VL_GTS_IQQ(48, 0xffffff800000ULL, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)
                             ? 0x1800000U : (0xffffffU 
                                             & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__xr 
        = __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__8__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__10__sh 
        = (3U > (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__stage));
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__10__v 
        = (0xffffffffffffULL & (VL_EXTENDS_QI(48,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ar) 
                                - VL_EXTENDS_QI(48,24, 
                                                (0xffffffU 
                                                 & vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__tr))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q 
        = (0xffffffffffffULL & VL_SHIFTRS_QQI(48,48,32, __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__10__v, __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__10__sh));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__half 
        = ((0U != __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__10__sh) 
           & ((0x2fU >= (0x3fU & (__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__10__sh 
                                  - (IData)(1U)))) 
              && (1U & (IData)((__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__10__v 
                                >> (0x3fU & (__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__10__sh 
                                             - (IData)(1U))))))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__rest 
        = (VL_LTS_III(32, 1U, __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__10__sh) 
           & (0U != (__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__10__v 
                     & (VL_SHIFTL_QQI(48,48,32, 1ULL, 
                                      (__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__10__sh 
                                       - (IData)(1U))) 
                        - 1ULL))));
    if (((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__half) 
         & ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__rest) 
            | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)))) {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q 
            = (0xffffffffffffULL & (1ULL + vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q));
    }
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__10__Vfuncout 
        = (VL_LTS_IQQ(48, 0x7fffffULL, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)
            ? 0x17fffffU : (VL_GTS_IQQ(48, 0xffffff800000ULL, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)
                             ? 0x1800000U : (0xffffffU 
                                             & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__yr 
        = __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__10__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__9__sh 
        = (3U > (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__stage));
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__9__v 
        = (0xffffffffffffULL & (VL_EXTENDS_QI(48,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ai) 
                                + VL_EXTENDS_QI(48,24, 
                                                (0xffffffU 
                                                 & vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ti))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q 
        = (0xffffffffffffULL & VL_SHIFTRS_QQI(48,48,32, __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__9__v, __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__9__sh));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__half 
        = ((0U != __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__9__sh) 
           & ((0x2fU >= (0x3fU & (__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__9__sh 
                                  - (IData)(1U)))) 
              && (1U & (IData)((__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__9__v 
                                >> (0x3fU & (__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__9__sh 
                                             - (IData)(1U))))))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__rest 
        = (VL_LTS_III(32, 1U, __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__9__sh) 
           & (0U != (__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__9__v 
                     & (VL_SHIFTL_QQI(48,48,32, 1ULL, 
                                      (__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__9__sh 
                                       - (IData)(1U))) 
                        - 1ULL))));
    if (((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__half) 
         & ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__rest) 
            | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)))) {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q 
            = (0xffffffffffffULL & (1ULL + vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q));
    }
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__9__Vfuncout 
        = (VL_LTS_IQQ(48, 0x7fffffULL, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)
            ? 0x17fffffU : (VL_GTS_IQQ(48, 0xffffff800000ULL, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)
                             ? 0x1800000U : (0xffffffU 
                                             & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__xi 
        = __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__9__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__11__sh 
        = (3U > (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__stage));
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__11__v 
        = (0xffffffffffffULL & (VL_EXTENDS_QI(48,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ai) 
                                - VL_EXTENDS_QI(48,24, 
                                                (0xffffffU 
                                                 & vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ti))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q 
        = (0xffffffffffffULL & VL_SHIFTRS_QQI(48,48,32, __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__11__v, __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__11__sh));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__half 
        = ((0U != __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__11__sh) 
           & ((0x2fU >= (0x3fU & (__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__11__sh 
                                  - (IData)(1U)))) 
              && (1U & (IData)((__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__11__v 
                                >> (0x3fU & (__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__11__sh 
                                             - (IData)(1U))))))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__rest 
        = (VL_LTS_III(32, 1U, __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__11__sh) 
           & (0U != (__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__11__v 
                     & (VL_SHIFTL_QQI(48,48,32, 1ULL, 
                                      (__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__11__sh 
                                       - (IData)(1U))) 
                        - 1ULL))));
    if (((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__half) 
         & ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__rest) 
            | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)))) {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q 
            = (0xffffffffffffULL & (1ULL + vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q));
    }
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__11__Vfuncout 
        = (VL_LTS_IQQ(48, 0x7fffffULL, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)
            ? 0x17fffffU : (VL_GTS_IQQ(48, 0xffffff800000ULL, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)
                             ? 0x1800000U : (0xffffffU 
                                             & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__yi 
        = __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__11__Vfuncout;
    if (vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__scaling) {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ia 
            = (0x7fU & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt));
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ib 
            = (0x7fU & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt));
    } else {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ia 
            = (0x7fU & (VL_SHIFTL_III(7,7,32, ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt) 
                                               - (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__pos)), 1U) 
                        | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__pos)));
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ib 
            = (0x7fU & ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ia) 
                        | ((IData)(1U) << (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__stage))));
    }
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__k 
        = (0x3fU & ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__pos) 
                    << (0xfU & ((IData)(6U) - (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__stage)))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__v 
        = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__v;
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state 
        = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state;
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hr 
        = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hr;
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hi 
        = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hi;
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cos_k 
        = (0x3ffffU & ((0x20U >= (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__k))
                        ? ([&]() {
                    vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k 
                        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__k;
                    vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__Vfuncout 
                        = ((0x20U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k))
                            ? 0U : ((0x10U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k))
                                     ? ((8U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k))
                                         ? ((4U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k))
                                             ? ((2U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k))
                                                 ? 
                                                ((1U 
                                                  & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k))
                                                  ? 0xc90U
                                                  : 0x1918U)
                                                 : 
                                                ((1U 
                                                  & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k))
                                                  ? 0x2590U
                                                  : 0x31f1U))
                                             : ((2U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k))
                                                 ? 
                                                ((1U 
                                                  & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k))
                                                  ? 0x3e34U
                                                  : 0x4a50U)
                                                 : 
                                                ((1U 
                                                  & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k))
                                                  ? 0x563eU
                                                  : 0x61f8U)))
                                         : ((4U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k))
                                             ? ((2U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k))
                                                 ? 
                                                ((1U 
                                                  & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k))
                                                  ? 0x6d74U
                                                  : 0x78adU)
                                                 : 
                                                ((1U 
                                                  & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k))
                                                  ? 0x839cU
                                                  : 0x8e3aU))
                                             : ((2U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k))
                                                 ? 
                                                ((1U 
                                                  & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k))
                                                  ? 0x9880U
                                                  : 0xa268U)
                                                 : 
                                                ((1U 
                                                  & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k))
                                                  ? 0xabebU
                                                  : 0xb505U))))
                                     : ((8U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k))
                                         ? ((4U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k))
                                             ? ((2U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k))
                                                 ? 
                                                ((1U 
                                                  & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k))
                                                  ? 0xbdafU
                                                  : 0xc5e4U)
                                                 : 
                                                ((1U 
                                                  & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k))
                                                  ? 0xcd9fU
                                                  : 0xd4dbU))
                                             : ((2U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k))
                                                 ? 
                                                ((1U 
                                                  & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k))
                                                  ? 0xdb94U
                                                  : 0xe1c6U)
                                                 : 
                                                ((1U 
                                                  & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k))
                                                  ? 0xe76cU
                                                  : 0xec83U)))
                                         : ((4U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k))
                                             ? ((2U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k))
                                                 ? 
                                                ((1U 
                                                  & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k))
                                                  ? 0xf109U
                                                  : 0xf4faU)
                                                 : 
                                                ((1U 
                                                  & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k))
                                                  ? 0xf854U
                                                  : 0xfb15U))
                                             : ((2U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k))
                                                 ? 
                                                ((1U 
                                                  & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k))
                                                  ? 0xfd3bU
                                                  : 0xfec4U)
                                                 : 
                                                ((1U 
                                                  & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k))
                                                  ? 0xffb1U
                                                  : 0x10000U))))));
                }(), vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__Vfuncout)
                        : (- ([&]() {
                        vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k 
                            = (0x3fU & (- (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__k)));
                        vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__Vfuncout 
                            = ((0x20U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k))
                                ? 0U : ((0x10U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k))
                                         ? ((8U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k))
                                             ? ((4U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k))
                                                 ? 
                                                ((2U 
                                                  & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k))
                                                  ? 
                                                 ((1U 
                                                   & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k))
                                                   ? 0xc90U
                                                   : 0x1918U)
                                                  : 
                                                 ((1U 
                                                   & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k))
                                                   ? 0x2590U
                                                   : 0x31f1U))
                                                 : 
                                                ((2U 
                                                  & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k))
                                                  ? 
                                                 ((1U 
                                                   & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k))
                                                   ? 0x3e34U
                                                   : 0x4a50U)
                                                  : 
                                                 ((1U 
                                                   & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k))
                                                   ? 0x563eU
                                                   : 0x61f8U)))
                                             : ((4U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k))
                                                 ? 
                                                ((2U 
                                                  & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k))
                                                  ? 
                                                 ((1U 
                                                   & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k))
                                                   ? 0x6d74U
                                                   : 0x78adU)
                                                  : 
                                                 ((1U 
                                                   & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k))
                                                   ? 0x839cU
                                                   : 0x8e3aU))
                                                 : 
                                                ((2U 
                                                  & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k))
                                                  ? 
                                                 ((1U 
                                                   & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k))
                                                   ? 0x9880U
                                                   : 0xa268U)
                                                  : 
                                                 ((1U 
                                                   & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k))
                                                   ? 0xabebU
                                                   : 0xb505U))))
                                         : ((8U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k))
                                             ? ((4U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k))
                                                 ? 
                                                ((2U 
                                                  & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k))
                                                  ? 
                                                 ((1U 
                                                   & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k))
                                                   ? 0xbdafU
                                                   : 0xc5e4U)
                                                  : 
                                                 ((1U 
                                                   & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k))
                                                   ? 0xcd9fU
                                                   : 0xd4dbU))
                                                 : 
                                                ((2U 
                                                  & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k))
                                                  ? 
                                                 ((1U 
                                                   & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k))
                                                   ? 0xdb94U
                                                   : 0xe1c6U)
                                                  : 
                                                 ((1U 
                                                   & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k))
                                                   ? 0xe76cU
                                                   : 0xec83U)))
                                             : ((4U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k))
                                                 ? 
                                                ((2U 
                                                  & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k))
                                                  ? 
                                                 ((1U 
                                                   & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k))
                                                   ? 0xf109U
                                                   : 0xf4faU)
                                                  : 
                                                 ((1U 
                                                   & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k))
                                                   ? 0xf854U
                                                   : 0xfb15U))
                                                 : 
                                                ((2U 
                                                  & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k))
                                                  ? 
                                                 ((1U 
                                                   & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k))
                                                   ? 0xfd3bU
                                                   : 0xfec4U)
                                                  : 
                                                 ((1U 
                                                   & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k))
                                                   ? 0xffb1U
                                                   : 0x10000U))))));
                    }(), vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__Vfuncout))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__sin_k 
        = ((0x20U >= (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__k))
            ? ([&]() {
                vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k 
                    = (0x3fU & ((IData)(0x20U) - (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__k)));
                vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__Vfuncout 
                    = ((0x20U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k))
                        ? 0U : ((0x10U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k))
                                 ? ((8U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k))
                                     ? ((4U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k))
                                         ? ((2U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k))
                                             ? ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k))
                                                 ? 0xc90U
                                                 : 0x1918U)
                                             : ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k))
                                                 ? 0x2590U
                                                 : 0x31f1U))
                                         : ((2U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k))
                                             ? ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k))
                                                 ? 0x3e34U
                                                 : 0x4a50U)
                                             : ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k))
                                                 ? 0x563eU
                                                 : 0x61f8U)))
                                     : ((4U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k))
                                         ? ((2U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k))
                                             ? ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k))
                                                 ? 0x6d74U
                                                 : 0x78adU)
                                             : ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k))
                                                 ? 0x839cU
                                                 : 0x8e3aU))
                                         : ((2U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k))
                                             ? ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k))
                                                 ? 0x9880U
                                                 : 0xa268U)
                                             : ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k))
                                                 ? 0xabebU
                                                 : 0xb505U))))
                                 : ((8U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k))
                                     ? ((4U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k))
                                         ? ((2U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k))
                                             ? ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k))
                                                 ? 0xbdafU
                                                 : 0xc5e4U)
                                             : ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k))
                                                 ? 0xcd9fU
                                                 : 0xd4dbU))
                                         : ((2U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k))
                                             ? ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k))
                                                 ? 0xdb94U
                                                 : 0xe1c6U)
                                             : ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k))
                                                 ? 0xe76cU
                                                 : 0xec83U)))
                                     : ((4U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k))
                                         ? ((2U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k))
                                             ? ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k))
                                                 ? 0xf109U
                                                 : 0xf4faU)
                                             : ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k))
                                                 ? 0xf854U
                                                 : 0xfb15U))
                                         : ((2U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k))
                                             ? ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k))
                                                 ? 0xfd3bU
                                                 : 0xfec4U)
                                             : ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k))
                                                 ? 0xffb1U
                                                 : 0x10000U))))));
            }(), vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__Vfuncout)
            : ([&]() {
                vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k 
                    = (0x3fU & ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__k) 
                                - (IData)(0x20U)));
                vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__Vfuncout 
                    = ((0x20U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k))
                        ? 0U : ((0x10U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k))
                                 ? ((8U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k))
                                     ? ((4U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k))
                                         ? ((2U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k))
                                             ? ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k))
                                                 ? 0xc90U
                                                 : 0x1918U)
                                             : ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k))
                                                 ? 0x2590U
                                                 : 0x31f1U))
                                         : ((2U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k))
                                             ? ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k))
                                                 ? 0x3e34U
                                                 : 0x4a50U)
                                             : ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k))
                                                 ? 0x563eU
                                                 : 0x61f8U)))
                                     : ((4U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k))
                                         ? ((2U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k))
                                             ? ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k))
                                                 ? 0x6d74U
                                                 : 0x78adU)
                                             : ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k))
                                                 ? 0x839cU
                                                 : 0x8e3aU))
                                         : ((2U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k))
                                             ? ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k))
                                                 ? 0x9880U
                                                 : 0xa268U)
                                             : ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k))
                                                 ? 0xabebU
                                                 : 0xb505U))))
                                 : ((8U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k))
                                     ? ((4U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k))
                                         ? ((2U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k))
                                             ? ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k))
                                                 ? 0xbdafU
                                                 : 0xc5e4U)
                                             : ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k))
                                                 ? 0xcd9fU
                                                 : 0xd4dbU))
                                         : ((2U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k))
                                             ? ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k))
                                                 ? 0xdb94U
                                                 : 0xe1c6U)
                                             : ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k))
                                                 ? 0xe76cU
                                                 : 0xec83U)))
                                     : ((4U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k))
                                         ? ((2U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k))
                                             ? ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k))
                                                 ? 0xf109U
                                                 : 0xf4faU)
                                             : ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k))
                                                 ? 0xf854U
                                                 : 0xfb15U))
                                         : ((2U & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k))
                                             ? ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k))
                                                 ? 0xfd3bU
                                                 : 0xfec4U)
                                             : ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k))
                                                 ? 0xffb1U
                                                 : 0x10000U))))));
            }(), vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__Vfuncout));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__x_im_p 
        = (0xffffffffffffULL & (VL_MULS_QQQ(48, (0xffffffffffffULL 
                                                 & VL_EXTENDS_QI(48,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__yi)), 
                                            (0xffffffffffffULL 
                                             & VL_EXTENDS_QI(48,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hr))) 
                                - VL_MULS_QQQ(48, (0xffffffffffffULL 
                                                   & VL_EXTENDS_QI(48,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__yr)), 
                                              (0xffffffffffffULL 
                                               & VL_EXTENDS_QI(48,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hi)))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__x_re_p 
        = (0xffffffffffffULL & (VL_MULS_QQQ(48, (0xffffffffffffULL 
                                                 & VL_EXTENDS_QI(48,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__yr)), 
                                            (0xffffffffffffULL 
                                             & VL_EXTENDS_QI(48,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hr))) 
                                + VL_MULS_QQQ(48, (0xffffffffffffULL 
                                                   & VL_EXTENDS_QI(48,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__yi)), 
                                              (0xffffffffffffULL 
                                               & VL_EXTENDS_QI(48,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hi)))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__h_re_p 
        = (0xfffffffffULL & (VL_MULS_QQQ(36, (0xfffffffffULL 
                                              & VL_EXTENDS_QI(36,16, (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__gi))), 
                                         (0xfffffffffULL 
                                          & VL_EXTENDS_QI(36,18, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_cos))) 
                             - VL_MULS_QQQ(36, (0xfffffffffULL 
                                                & VL_EXTENDS_QI(36,16, (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__gq))), 
                                           (0xfffffffffULL 
                                            & VL_EXTENDS_QI(36,18, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_sin)))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__h_im_p 
        = (0xfffffffffULL & (VL_MULS_QQQ(36, (0xfffffffffULL 
                                              & VL_EXTENDS_QI(36,16, (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__gi))), 
                                         (0xfffffffffULL 
                                          & VL_EXTENDS_QI(36,18, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_sin))) 
                             + VL_MULS_QQQ(36, (0xfffffffffULL 
                                                & VL_EXTENDS_QI(36,16, (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__gq))), 
                                           (0xfffffffffULL 
                                            & VL_EXTENDS_QI(36,18, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_cos)))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_rdata[0U] 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem
        [vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__tp][0U];
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_rdata[1U] 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem
        [vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__tp][1U];
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_rdata[2U] 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem
        [vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__tp][2U];
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__grid_b 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__grid_ram__DOT__mem
        [((3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))
           ? (((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__row) 
               << 5U) | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__col))
           : ((0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))
               ? (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__idx)
               : ((0xfe0U & (((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j) 
                              - (IData)(0x10U)) << 5U)) 
                  | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__n))))];
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__tp 
        = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__tp;
    if (__Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem__v0) {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem[__Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem__v0][0U] 
            = __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem__v0[0U];
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem[__Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem__v0][1U] 
            = __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem__v0[1U];
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem[__Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem__v0][2U] 
            = __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem__v0[2U];
    }
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__idx 
        = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__idx;
    if (__Vdlyvset__tb_ofdm_compare__DOT__dut__DOT__grid_ram__DOT__mem__v0) {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__grid_ram__DOT__mem[__Vdlyvdim0__tb_ofdm_compare__DOT__dut__DOT__grid_ram__DOT__mem__v0] 
            = __Vdlyvval__tb_ofdm_compare__DOT__dut__DOT__grid_ram__DOT__mem__v0;
    }
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__n 
        = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__n;
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__row 
        = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__row;
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__col 
        = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__col;
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j 
        = __Vdly__tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j;
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate 
        = __Vdly__tb_ofdm_compare__DOT__dut__DOT__rstate;
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__ph_del 
        = VL_SHIFTL_III(32,32,32, ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__row) 
                                   * (0xffffU & vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_rdata[0U])), 0x19U);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__ph_dopp 
        = VL_MULS_III(32, ((vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_rdata[1U] 
                            << 0x10U) | (vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_rdata[0U] 
                                         >> 0x10U)), 
                      (0xffffU & ((IData)(0x50U) + 
                                  ((IData)(0x90U) * (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__col)))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__last_j 
        = (0x8fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j));
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__21__x 
        = (0xffffffU & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__grid_b));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__Vstatic__r 
        = (0x1fffffU & VL_EXTENDS_II(21,20, (0xfffffU 
                                             & (__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__21__x 
                                                >> 4U))));
    if ((IData)(((__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__21__x 
                  >> 3U) & (0U != (0x17U & __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__21__x))))) {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__Vstatic__r 
            = (0x1fffffU & ((IData)(1U) + vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__Vstatic__r));
    }
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__21__Vfuncout 
        = (VL_LTS_III(21, 0x7fffU, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__Vstatic__r)
            ? 0x17fffU : (VL_GTS_III(21, 0x1f8000U, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__Vstatic__r)
                           ? 0x18000U : (0xffffU & vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__Vstatic__r)));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__i 
        = __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__21__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__22__x 
        = (0xffffffU & (IData)((vlSelf->tb_ofdm_compare__DOT__dut__DOT__grid_b 
                                >> 0x18U)));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__Vstatic__r 
        = (0x1fffffU & VL_EXTENDS_II(21,20, (0xfffffU 
                                             & (__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__22__x 
                                                >> 4U))));
    if ((IData)(((__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__22__x 
                  >> 3U) & (0U != (0x17U & __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__22__x))))) {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__Vstatic__r 
            = (0x1fffffU & ((IData)(1U) + vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__Vstatic__r));
    }
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__22__Vfuncout 
        = (VL_LTS_III(21, 0x7fffU, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__Vstatic__r)
            ? 0x17fffU : (VL_GTS_III(21, 0x1f8000U, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__Vstatic__r)
                           ? 0x18000U : (0xffffU & vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__Vstatic__r)));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q 
        = __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__22__Vfuncout;
    vlSelf->tb_ofdm_compare__DOT__dut__DOT____VdfgTmp_h833f2c5f__0 
        = ((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate)) 
           & (4U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state)));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__f_ssof 
        = ((0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))
            ? ((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state)) 
               & (0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row)))
            : ((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state)) 
               & (0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__idle = 
        ((0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tstate)) 
         & (0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate)));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__t_sv = 
        ((0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate)) 
         & (4U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state)));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__r_sv = 
        ((4U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state)) 
         & (0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate)));
    if ((1U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tstate))) {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__grid_ram__a_wdata 
            = vlSelf->tb_ofdm_compare__DOT__dut__DOT__map_data;
        vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__grid_ram__a_addr 
            = vlSelf->tb_ofdm_compare__DOT__dut__DOT__map_index;
        vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__grid_ram__a_we 
            = vlSelf->tb_ofdm_compare__DOT__dut__DOT__map_valid;
    } else if ((1U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))) {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__grid_ram__a_wdata 
            = (((QData)((IData)((0xfU & (- (IData)(
                                                   (vlSelf->tb_ofdm_compare__DOT__dut__DOT__rx_rdata 
                                                    >> 0x1fU)))))) 
                << 0x2cU) | (((QData)((IData)((vlSelf->tb_ofdm_compare__DOT__dut__DOT__rx_rdata 
                                               >> 0x10U))) 
                              << 0x1cU) | (QData)((IData)(
                                                          ((0xf00000U 
                                                            & ((- (IData)(
                                                                          (1U 
                                                                           & (vlSelf->tb_ofdm_compare__DOT__dut__DOT__rx_rdata 
                                                                              >> 0xfU)))) 
                                                               << 0x14U)) 
                                                           | (0xffff0U 
                                                              & (vlSelf->tb_ofdm_compare__DOT__dut__DOT__rx_rdata 
                                                                 << 4U)))))));
        vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__grid_ram__a_addr 
            = (((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__m) 
                << 5U) | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__n));
        vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__grid_ram__a_we 
            = (2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state));
    } else if ((3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))) {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__grid_ram__a_wdata 
            = vlSelf->tb_ofdm_compare__DOT__dut__DOT__eq_wdata;
        vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__grid_ram__a_addr 
            = vlSelf->tb_ofdm_compare__DOT__dut__DOT__eq_waddr;
        vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__grid_ram__a_we 
            = vlSelf->tb_ofdm_compare__DOT__dut__DOT__eq_we;
    } else {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__grid_ram__a_wdata 
            = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem
            [vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt];
        if ((0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))) {
            vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__grid_ram__a_addr 
                = (((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row) 
                    << 5U) | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__col));
            vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__grid_ram__a_we 
                = ((3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state)) 
                   & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__r_sv));
        } else {
            vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__grid_ram__a_addr 
                = (((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row) 
                    << 5U) | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__col));
            vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__grid_ram__a_we 
                = ((3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state)) 
                   & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__t_sv));
        }
    }
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__widx 
        = ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__f_ssof)
            ? 0U : (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt));
}

VL_INLINE_OPT void Vtb_ofdm_compare___024root___nba_comb__TOP__0(Vtb_ofdm_compare___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root___nba_comb__TOP__0\n"); );
    // Body
    vlSelf->tb_ofdm_compare__DOT____Vcellinp__dut__rxw_wdata 
        = ((0x121fU >= (IData)(vlSelf->tb_ofdm_compare__DOT__rx_addr))
            ? vlSelf->tb_ofdm_compare__DOT__samples
           [vlSelf->tb_ofdm_compare__DOT__rx_addr] : 0U);
    vlSelf->tb_ofdm_compare__DOT____Vcellinp__dut__csi_wdata[0U] 
        = vlSelf->tb_ofdm_compare__DOT__taps[vlSelf->tb_ofdm_compare__DOT__idx][0U];
    vlSelf->tb_ofdm_compare__DOT____Vcellinp__dut__csi_wdata[1U] 
        = vlSelf->tb_ofdm_compare__DOT__taps[vlSelf->tb_ofdm_compare__DOT__idx][1U];
    vlSelf->tb_ofdm_compare__DOT____Vcellinp__dut__csi_wdata[2U] 
        = vlSelf->tb_ofdm_compare__DOT__taps[vlSelf->tb_ofdm_compare__DOT__idx][2U];
}

VL_INLINE_OPT void Vtb_ofdm_compare___024root___nba_comb__TOP__1(Vtb_ofdm_compare___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root___nba_comb__TOP__1\n"); );
    // Body
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__go_tx = 
        ((IData)(vlSelf->tb_ofdm_compare__DOT__tx_start) 
         & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__idle));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__go_rx = 
        ((IData)(vlSelf->tb_ofdm_compare__DOT__rx_start) 
         & ((~ (IData)(vlSelf->tb_ofdm_compare__DOT__tx_start)) 
            & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__idle)));
}

void Vtb_ofdm_compare___024root___eval_nba(Vtb_ofdm_compare___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root___eval_nba\n"); );
    // Body
    if ((1ULL & vlSelf->__VnbaTriggered.word(0U))) {
        Vtb_ofdm_compare___024root___nba_sequent__TOP__0(vlSelf);
        vlSelf->__Vm_traceActivity[3U] = 1U;
    }
    if ((0xeULL & vlSelf->__VnbaTriggered.word(0U))) {
        Vtb_ofdm_compare___024root___nba_comb__TOP__0(vlSelf);
    }
    if ((0xfULL & vlSelf->__VnbaTriggered.word(0U))) {
        Vtb_ofdm_compare___024root___nba_comb__TOP__1(vlSelf);
    }
}

void Vtb_ofdm_compare___024root___timing_resume(Vtb_ofdm_compare___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root___timing_resume\n"); );
    // Body
    if ((2ULL & vlSelf->__VactTriggered.word(0U))) {
        vlSelf->__VtrigSched_h02fe27b0__0.resume("@(negedge tb_ofdm_compare.clk)");
    }
    if ((4ULL & vlSelf->__VactTriggered.word(0U))) {
        vlSelf->__VtrigSched_h7024fd61__0.resume("@([changed] (3'h4 == tb_ofdm_compare.dut.tstate))");
    }
    if ((8ULL & vlSelf->__VactTriggered.word(0U))) {
        vlSelf->__VtrigSched_ha1f19267__0.resume("@([changed] (3'h5 == tb_ofdm_compare.dut.rstate))");
    }
    if ((0x10ULL & vlSelf->__VactTriggered.word(0U))) {
        vlSelf->__VdlySched.resume();
    }
}

void Vtb_ofdm_compare___024root___timing_commit(Vtb_ofdm_compare___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root___timing_commit\n"); );
    // Body
    if ((! (2ULL & vlSelf->__VactTriggered.word(0U)))) {
        vlSelf->__VtrigSched_h02fe27b0__0.commit("@(negedge tb_ofdm_compare.clk)");
    }
    if ((! (4ULL & vlSelf->__VactTriggered.word(0U)))) {
        vlSelf->__VtrigSched_h7024fd61__0.commit("@([changed] (3'h4 == tb_ofdm_compare.dut.tstate))");
    }
    if ((! (8ULL & vlSelf->__VactTriggered.word(0U)))) {
        vlSelf->__VtrigSched_ha1f19267__0.commit("@([changed] (3'h5 == tb_ofdm_compare.dut.rstate))");
    }
}

void Vtb_ofdm_compare___024root___eval_triggers__act(Vtb_ofdm_compare___024root* vlSelf);

bool Vtb_ofdm_compare___024root___eval_phase__act(Vtb_ofdm_compare___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root___eval_phase__act\n"); );
    // Init
    VlTriggerVec<5> __VpreTriggered;
    CData/*0:0*/ __VactExecute;
    // Body
    Vtb_ofdm_compare___024root___eval_triggers__act(vlSelf);
    Vtb_ofdm_compare___024root___timing_commit(vlSelf);
    __VactExecute = vlSelf->__VactTriggered.any();
    if (__VactExecute) {
        __VpreTriggered.andNot(vlSelf->__VactTriggered, vlSelf->__VnbaTriggered);
        vlSelf->__VnbaTriggered.thisOr(vlSelf->__VactTriggered);
        Vtb_ofdm_compare___024root___timing_resume(vlSelf);
        Vtb_ofdm_compare___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

bool Vtb_ofdm_compare___024root___eval_phase__nba(Vtb_ofdm_compare___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root___eval_phase__nba\n"); );
    // Init
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = vlSelf->__VnbaTriggered.any();
    if (__VnbaExecute) {
        Vtb_ofdm_compare___024root___eval_nba(vlSelf);
        vlSelf->__VnbaTriggered.clear();
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_ofdm_compare___024root___dump_triggers__nba(Vtb_ofdm_compare___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_ofdm_compare___024root___dump_triggers__act(Vtb_ofdm_compare___024root* vlSelf);
#endif  // VL_DEBUG

void Vtb_ofdm_compare___024root___eval(Vtb_ofdm_compare___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root___eval\n"); );
    // Init
    IData/*31:0*/ __VnbaIterCount;
    CData/*0:0*/ __VnbaContinue;
    // Body
    __VnbaIterCount = 0U;
    __VnbaContinue = 1U;
    while (__VnbaContinue) {
        if (VL_UNLIKELY((0x64U < __VnbaIterCount))) {
#ifdef VL_DEBUG
            Vtb_ofdm_compare___024root___dump_triggers__nba(vlSelf);
#endif
            VL_FATAL_MT("/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_ofdm_compare.v", 2, "", "NBA region did not converge.");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        __VnbaContinue = 0U;
        vlSelf->__VactIterCount = 0U;
        vlSelf->__VactContinue = 1U;
        while (vlSelf->__VactContinue) {
            if (VL_UNLIKELY((0x64U < vlSelf->__VactIterCount))) {
#ifdef VL_DEBUG
                Vtb_ofdm_compare___024root___dump_triggers__act(vlSelf);
#endif
                VL_FATAL_MT("/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_ofdm_compare.v", 2, "", "Active region did not converge.");
            }
            vlSelf->__VactIterCount = ((IData)(1U) 
                                       + vlSelf->__VactIterCount);
            vlSelf->__VactContinue = 0U;
            if (Vtb_ofdm_compare___024root___eval_phase__act(vlSelf)) {
                vlSelf->__VactContinue = 1U;
            }
        }
        if (Vtb_ofdm_compare___024root___eval_phase__nba(vlSelf)) {
            __VnbaContinue = 1U;
        }
    }
}

#ifdef VL_DEBUG
void Vtb_ofdm_compare___024root___eval_debug_assertions(Vtb_ofdm_compare___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root___eval_debug_assertions\n"); );
}
#endif  // VL_DEBUG
