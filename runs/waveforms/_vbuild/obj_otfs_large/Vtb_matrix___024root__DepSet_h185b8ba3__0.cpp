// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_matrix.h for the primary calling header

#include "Vtb_matrix__pch.h"
#include "Vtb_matrix___024root.h"

VlCoroutine Vtb_matrix___024root___eval_initial__TOP__Vtiming__0(Vtb_matrix___024root* vlSelf);
VlCoroutine Vtb_matrix___024root___eval_initial__TOP__Vtiming__1(Vtb_matrix___024root* vlSelf);
VlCoroutine Vtb_matrix___024root___eval_initial__TOP__Vtiming__2(Vtb_matrix___024root* vlSelf);

void Vtb_matrix___024root___eval_initial(Vtb_matrix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root___eval_initial\n"); );
    // Body
    vlSelf->__Vm_traceActivity[1U] = 1U;
    Vtb_matrix___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    Vtb_matrix___024root___eval_initial__TOP__Vtiming__1(vlSelf);
    Vtb_matrix___024root___eval_initial__TOP__Vtiming__2(vlSelf);
    vlSelf->__Vtrigprevexpr___TOP__tb_matrix__DOT__clk__0 
        = vlSelf->tb_matrix__DOT__clk;
    vlSelf->__Vtrigprevexpr_hfbe39971__0 = (4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tstate));
    vlSelf->__Vtrigprevexpr_h9328e9bb__0 = (4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate));
}

VL_INLINE_OPT VlCoroutine Vtb_matrix___024root___eval_initial__TOP__Vtiming__1(Vtb_matrix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root___eval_initial__TOP__Vtiming__1\n"); );
    // Body
    co_await vlSelf->__VdlySched.delay(0xba43b7400ULL, 
                                       nullptr, "/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_matrix.v", 
                                       73);
    VL_WRITEF("FAIL timeout\n");
    VL_STOP_MT("/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_matrix.v", 73, "");
}

VL_INLINE_OPT VlCoroutine Vtb_matrix___024root___eval_initial__TOP__Vtiming__2(Vtb_matrix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root___eval_initial__TOP__Vtiming__2\n"); );
    // Body
    while (1U) {
        co_await vlSelf->__VdlySched.delay(0x2710ULL, 
                                           nullptr, 
                                           "/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_matrix.v", 
                                           17);
        vlSelf->tb_matrix__DOT__clk = (1U & (~ (IData)(vlSelf->tb_matrix__DOT__clk)));
    }
}

VL_INLINE_OPT void Vtb_matrix___024root___act_comb__TOP__0(Vtb_matrix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root___act_comb__TOP__0\n"); );
    // Body
    vlSelf->tb_matrix__DOT__dut__DOT__tap_we = ((IData)(vlSelf->tb_matrix__DOT__csi_we) 
                                                | (6U 
                                                   == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state)));
    vlSelf->tb_matrix__DOT__dut__DOT__go_tx = ((IData)(vlSelf->tb_matrix__DOT__tx_start) 
                                               & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__idle));
    vlSelf->tb_matrix__DOT____Vcellinp__dut__rxw_wdata 
        = ((0x221fU >= (IData)(vlSelf->tb_matrix__DOT__addr))
            ? vlSelf->tb_matrix__DOT__samples[vlSelf->tb_matrix__DOT__addr]
            : 0U);
    if ((6U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state))) {
        vlSelf->tb_matrix__DOT__dut__DOT__tap_waddr 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__tap;
        vlSelf->tb_matrix__DOT__dut__DOT__tap_wdata[0U] 
            = (((IData)((((QData)((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gain)) 
                          << 0x20U) | (QData)((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__inc)))) 
                << 0x10U) | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__d));
        vlSelf->tb_matrix__DOT__dut__DOT__tap_wdata[1U] 
            = (((IData)((((QData)((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gain)) 
                          << 0x20U) | (QData)((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__inc)))) 
                >> 0x10U) | ((IData)(((((QData)((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gain)) 
                                        << 0x20U) | (QData)((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__inc))) 
                                      >> 0x20U)) << 0x10U));
        vlSelf->tb_matrix__DOT__dut__DOT__tap_wdata[2U] 
            = ((IData)(((((QData)((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gain)) 
                          << 0x20U) | (QData)((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__inc))) 
                        >> 0x20U)) >> 0x10U);
    } else {
        vlSelf->tb_matrix__DOT__dut__DOT__tap_waddr 
            = vlSelf->tb_matrix__DOT__idx;
        vlSelf->tb_matrix__DOT__dut__DOT__tap_wdata[0U] 
            = vlSelf->tb_matrix__DOT__taps[vlSelf->tb_matrix__DOT__idx][0U];
        vlSelf->tb_matrix__DOT__dut__DOT__tap_wdata[1U] 
            = vlSelf->tb_matrix__DOT__taps[vlSelf->tb_matrix__DOT__idx][1U];
        vlSelf->tb_matrix__DOT__dut__DOT__tap_wdata[2U] 
            = vlSelf->tb_matrix__DOT__taps[vlSelf->tb_matrix__DOT__idx][2U];
    }
    vlSelf->tb_matrix__DOT__dut__DOT__go_rx = ((IData)(vlSelf->tb_matrix__DOT__rx_start) 
                                               & ((~ (IData)(vlSelf->tb_matrix__DOT__tx_start)) 
                                                  & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__idle)));
    vlSelf->tb_matrix__DOT__dut__DOT____VdfgTmp_h4ccaf9d3__0 
        = ((~ (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rx_bad)) 
           & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__go_rx));
    vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__u_sync__start 
        = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT____VdfgTmp_h4ccaf9d3__0) 
           & (0xffffU == (IData)(vlSelf->tb_matrix__DOT____Vcellinp__dut__rx_timing)));
}

void Vtb_matrix___024root___eval_act(Vtb_matrix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root___eval_act\n"); );
    // Body
    if ((0xeULL & vlSelf->__VactTriggered.word(0U))) {
        Vtb_matrix___024root___act_comb__TOP__0(vlSelf);
        vlSelf->__Vm_traceActivity[3U] = 1U;
    }
}

VL_INLINE_OPT void Vtb_matrix___024root___nba_sequent__TOP__0(Vtb_matrix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root___nba_sequent__TOP__0\n"); );
    // Init
    QData/*63:0*/ tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__q;
    tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__q = 0;
    CData/*0:0*/ tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__half;
    tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__half = 0;
    CData/*0:0*/ tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__rest;
    tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__rest = 0;
    QData/*57:0*/ tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__Vstatic__q;
    tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__Vstatic__q = 0;
    IData/*31:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_prbs__DOT__step__0__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_prbs__DOT__step__0__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_prbs__DOT__step__0__x;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_prbs__DOT__step__0__x = 0;
    IData/*31:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_prbs__DOT__step__1__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_prbs__DOT__step__1__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_prbs__DOT__step__1__x;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_prbs__DOT__step__1__x = 0;
    QData/*47:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__wide__2__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__wide__2__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__wide__2__w;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__wide__2__w = 0;
    IData/*16:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__fold__5__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__fold__5__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__fold__5__ph;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__fold__5__ph = 0;
    IData/*16:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__fold__6__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__fold__6__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__fold__6__ph;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__fold__6__ph = 0;
    IData/*16:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__7__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__7__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__7__i;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__7__i = 0;
    IData/*16:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__8__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__8__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__8__i;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__8__i = 0;
    IData/*16:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__9__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__9__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__9__i;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__9__i = 0;
    IData/*16:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__10__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__10__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__10__i;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__10__i = 0;
    IData/*31:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__11__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__11__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__11__i;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__11__i = 0;
    IData/*31:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__12__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__12__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__12__i;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__12__i = 0;
    IData/*24:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__13__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__13__Vfuncout = 0;
    QData/*63:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__13__v;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__13__v = 0;
    IData/*24:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__14__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__14__Vfuncout = 0;
    QData/*63:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__14__v;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__14__v = 0;
    IData/*24:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__15__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__15__Vfuncout = 0;
    QData/*63:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__15__v;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__15__v = 0;
    IData/*24:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__16__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__16__Vfuncout = 0;
    QData/*63:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__16__v;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__16__v = 0;
    IData/*16:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__fold__17__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__fold__17__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__fold__17__ph;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__fold__17__ph = 0;
    IData/*16:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__fold__18__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__fold__18__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__fold__18__ph;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__fold__18__ph = 0;
    IData/*16:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__19__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__19__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__19__i;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__19__i = 0;
    IData/*16:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__20__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__20__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__20__i;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__20__i = 0;
    IData/*16:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__21__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__21__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__21__i;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__21__i = 0;
    IData/*16:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__22__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__22__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__22__i;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__22__i = 0;
    IData/*24:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__23__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__23__Vfuncout = 0;
    QData/*57:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__23__v;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__23__v = 0;
    IData/*24:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__24__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__24__Vfuncout = 0;
    QData/*57:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__24__v;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__24__v = 0;
    IData/*24:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__29__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__29__Vfuncout = 0;
    QData/*47:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__29__v;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__29__v = 0;
    IData/*24:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__30__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__30__Vfuncout = 0;
    QData/*47:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__30__v;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__30__v = 0;
    IData/*24:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__31__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__31__Vfuncout = 0;
    QData/*47:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__31__v;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__31__v = 0;
    IData/*31:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__31__sh;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__31__sh = 0;
    IData/*24:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__32__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__32__Vfuncout = 0;
    QData/*47:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__32__v;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__32__v = 0;
    IData/*31:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__32__sh;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__32__sh = 0;
    IData/*24:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__33__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__33__Vfuncout = 0;
    QData/*47:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__33__v;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__33__v = 0;
    IData/*31:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__33__sh;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__33__sh = 0;
    IData/*24:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__34__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__34__Vfuncout = 0;
    QData/*47:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__34__v;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__34__v = 0;
    IData/*31:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__34__sh;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__34__sh = 0;
    CData/*4:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__bitrev__35__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__bitrev__35__Vfuncout = 0;
    CData/*4:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__bitrev__35__x;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__bitrev__35__x = 0;
    IData/*16:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__36__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__36__Vfuncout = 0;
    IData/*23:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__36__x;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__36__x = 0;
    IData/*16:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__37__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__37__Vfuncout = 0;
    IData/*23:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__37__x;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__37__x = 0;
    IData/*31:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__38__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__38__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__38__c;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__38__c = 0;
    CData/*0:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__38__en;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__38__en = 0;
    IData/*31:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__39__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__39__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__39__c;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__39__c = 0;
    CData/*0:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__39__en;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__39__en = 0;
    IData/*31:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__40__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__40__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__40__c;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__40__c = 0;
    CData/*0:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__40__en;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__40__en = 0;
    IData/*31:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__41__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__41__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__41__c;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__41__c = 0;
    CData/*0:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__41__en;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__41__en = 0;
    CData/*2:0*/ __Vdly__tb_matrix__DOT__dut__DOT__rstate;
    __Vdly__tb_matrix__DOT__dut__DOT__rstate = 0;
    CData/*2:0*/ __Vdly__tb_matrix__DOT__dut__DOT__tstate;
    __Vdly__tb_matrix__DOT__dut__DOT__tstate = 0;
    SData/*15:0*/ __Vdly__tb_matrix__DOT__dut__DOT__tx_len;
    __Vdly__tb_matrix__DOT__dut__DOT__tx_len = 0;
    CData/*1:0*/ __Vdlyvdim0__tb_matrix__DOT__dut__DOT__tap_ram__DOT__mem__v0;
    __Vdlyvdim0__tb_matrix__DOT__dut__DOT__tap_ram__DOT__mem__v0 = 0;
    VlWide<3>/*79:0*/ __Vdlyvval__tb_matrix__DOT__dut__DOT__tap_ram__DOT__mem__v0;
    VL_ZERO_W(80, __Vdlyvval__tb_matrix__DOT__dut__DOT__tap_ram__DOT__mem__v0);
    CData/*0:0*/ __Vdlyvset__tb_matrix__DOT__dut__DOT__tap_ram__DOT__mem__v0;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__tap_ram__DOT__mem__v0 = 0;
    CData/*0:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_prbs__DOT__done;
    __Vdly__tb_matrix__DOT__dut__DOT__u_prbs__DOT__done = 0;
    CData/*0:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_prbs__DOT__busy;
    __Vdly__tb_matrix__DOT__dut__DOT__u_prbs__DOT__busy = 0;
    SData/*11:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_prbs__DOT__idx;
    __Vdly__tb_matrix__DOT__dut__DOT__u_prbs__DOT__idx = 0;
    SData/*11:0*/ __Vdlyvdim0__tb_matrix__DOT__dut__DOT__ref_bit_ram__DOT__mem__v0;
    __Vdlyvdim0__tb_matrix__DOT__dut__DOT__ref_bit_ram__DOT__mem__v0 = 0;
    CData/*1:0*/ __Vdlyvval__tb_matrix__DOT__dut__DOT__ref_bit_ram__DOT__mem__v0;
    __Vdlyvval__tb_matrix__DOT__dut__DOT__ref_bit_ram__DOT__mem__v0 = 0;
    CData/*0:0*/ __Vdlyvset__tb_matrix__DOT__dut__DOT__ref_bit_ram__DOT__mem__v0;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__ref_bit_ram__DOT__mem__v0 = 0;
    QData/*40:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_sync__DOT__acc;
    __Vdly__tb_matrix__DOT__dut__DOT__u_sync__DOT__acc = 0;
    CData/*4:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_sync__DOT__d;
    __Vdly__tb_matrix__DOT__dut__DOT__u_sync__DOT__d = 0;
    SData/*13:0*/ __Vdlyvdim0__tb_matrix__DOT__dut__DOT__rx_ram__DOT__mem__v0;
    __Vdlyvdim0__tb_matrix__DOT__dut__DOT__rx_ram__DOT__mem__v0 = 0;
    IData/*31:0*/ __Vdlyvval__tb_matrix__DOT__dut__DOT__rx_ram__DOT__mem__v0;
    __Vdlyvval__tb_matrix__DOT__dut__DOT__rx_ram__DOT__mem__v0 = 0;
    CData/*0:0*/ __Vdlyvset__tb_matrix__DOT__dut__DOT__rx_ram__DOT__mem__v0;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__rx_ram__DOT__mem__v0 = 0;
    CData/*3:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__v;
    __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__v = 0;
    CData/*3:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__first;
    __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__first = 0;
    CData/*3:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__last;
    __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__last = 0;
    SData/*9:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__cnt;
    __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__cnt = 0;
    CData/*2:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__state;
    __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__state = 0;
    CData/*1:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__tap;
    __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__tap = 0;
    CData/*2:0*/ __Vdly__tb_matrix__DOT__dut__DOT__est_count;
    __Vdly__tb_matrix__DOT__dut__DOT__est_count = 0;
    CData/*1:0*/ __Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v0;
    __Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v0 = 0;
    CData/*4:0*/ __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v0;
    __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v0 = 0;
    CData/*0:0*/ __Vdlyvset__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v0;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v0 = 0;
    CData/*1:0*/ __Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_est__DOT__path_e__v0;
    __Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_est__DOT__path_e__v0 = 0;
    QData/*35:0*/ __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_e__v0;
    __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_e__v0 = 0;
    CData/*4:0*/ __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v1;
    __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v1 = 0;
    CData/*0:0*/ __Vdlyvset__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v1;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v1 = 0;
    QData/*35:0*/ __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_e__v1;
    __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_e__v1 = 0;
    CData/*4:0*/ __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v2;
    __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v2 = 0;
    CData/*0:0*/ __Vdlyvset__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v2;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v2 = 0;
    QData/*35:0*/ __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_e__v2;
    __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_e__v2 = 0;
    CData/*4:0*/ __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v3;
    __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v3 = 0;
    CData/*0:0*/ __Vdlyvset__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v3;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v3 = 0;
    QData/*35:0*/ __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_e__v3;
    __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_e__v3 = 0;
    CData/*4:0*/ __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v4;
    __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v4 = 0;
    CData/*0:0*/ __Vdlyvset__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v4;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v4 = 0;
    QData/*35:0*/ __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_e__v4;
    __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_e__v4 = 0;
    CData/*4:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__scan;
    __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__scan = 0;
    CData/*1:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__cn;
    __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__cn = 0;
    CData/*1:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__sn;
    __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__sn = 0;
    CData/*0:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__run;
    __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__run = 0;
    QData/*58:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__v;
    __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__v = 0;
    CData/*4:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__i;
    __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__i = 0;
    CData/*1:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_cpr__DOT__state;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cpr__DOT__state = 0;
    CData/*6:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_cpr__DOT__m;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cpr__DOT__m = 0;
    CData/*4:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_cpr__DOT__n;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cpr__DOT__n = 0;
    SData/*15:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_cpr__DOT__ptr;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cpr__DOT__ptr = 0;
    CData/*3:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__state;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__state = 0;
    CData/*0:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__go;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__go = 0;
    CData/*0:0*/ __Vdly__tb_matrix__DOT__dut__DOT__cg_fail;
    __Vdly__tb_matrix__DOT__dut__DOT__cg_fail = 0;
    CData/*7:0*/ __Vdly__tb_matrix__DOT__dut__DOT__cg_rounds;
    __Vdly__tb_matrix__DOT__dut__DOT__cg_rounds = 0;
    CData/*0:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__run;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__run = 0;
    CData/*0:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__v1;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__v1 = 0;
    SData/*11:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__i;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__i = 0;
    SData/*11:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__o;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__o = 0;
    SData/*11:0*/ __Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_cg__DOT__r_ram__DOT__mem__v0;
    __Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_cg__DOT__r_ram__DOT__mem__v0 = 0;
    QData/*47:0*/ __Vdlyvval__tb_matrix__DOT__dut__DOT__u_cg__DOT__r_ram__DOT__mem__v0;
    __Vdlyvval__tb_matrix__DOT__dut__DOT__u_cg__DOT__r_ram__DOT__mem__v0 = 0;
    CData/*0:0*/ __Vdlyvset__tb_matrix__DOT__dut__DOT__u_cg__DOT__r_ram__DOT__mem__v0;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__u_cg__DOT__r_ram__DOT__mem__v0 = 0;
    SData/*11:0*/ __Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_cg__DOT__p_ram__DOT__mem__v0;
    __Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_cg__DOT__p_ram__DOT__mem__v0 = 0;
    QData/*47:0*/ __Vdlyvval__tb_matrix__DOT__dut__DOT__u_cg__DOT__p_ram__DOT__mem__v0;
    __Vdlyvval__tb_matrix__DOT__dut__DOT__u_cg__DOT__p_ram__DOT__mem__v0 = 0;
    CData/*0:0*/ __Vdlyvset__tb_matrix__DOT__dut__DOT__u_cg__DOT__p_ram__DOT__mem__v0;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__u_cg__DOT__p_ram__DOT__mem__v0 = 0;
    SData/*11:0*/ __Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_cg__DOT__q_ram__DOT__mem__v0;
    __Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_cg__DOT__q_ram__DOT__mem__v0 = 0;
    QData/*47:0*/ __Vdlyvval__tb_matrix__DOT__dut__DOT__u_cg__DOT__q_ram__DOT__mem__v0;
    __Vdlyvval__tb_matrix__DOT__dut__DOT__u_cg__DOT__q_ram__DOT__mem__v0 = 0;
    CData/*0:0*/ __Vdlyvset__tb_matrix__DOT__dut__DOT__u_cg__DOT__q_ram__DOT__mem__v0;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__u_cg__DOT__q_ram__DOT__mem__v0 = 0;
    SData/*11:0*/ __Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_cg__DOT__t_ram__DOT__mem__v0;
    __Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_cg__DOT__t_ram__DOT__mem__v0 = 0;
    QData/*47:0*/ __Vdlyvval__tb_matrix__DOT__dut__DOT__u_cg__DOT__t_ram__DOT__mem__v0;
    __Vdlyvval__tb_matrix__DOT__dut__DOT__u_cg__DOT__t_ram__DOT__mem__v0 = 0;
    CData/*0:0*/ __Vdlyvset__tb_matrix__DOT__dut__DOT__u_cg__DOT__t_ram__DOT__mem__v0;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__u_cg__DOT__t_ram__DOT__mem__v0 = 0;
    CData/*6:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__l;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__l = 0;
    CData/*6:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__f;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__f = 0;
    VlWide<5>/*159:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g;
    VL_ZERO_W(160, __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g);
    QData/*59:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__xa;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__xa = 0;
    CData/*1:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__state;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__state = 0;
    SData/*11:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__out;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__out = 0;
    SData/*11:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__cnt;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__cnt = 0;
    CData/*1:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__p;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__p = 0;
    SData/*15:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__col_t;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__col_t = 0;
    CData/*6:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__v;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__v = 0;
    CData/*1:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__cn;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__cn = 0;
    CData/*1:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__sn;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__sn = 0;
    CData/*1:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__state;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__state = 0;
    IData/*31:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__quot;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__quot = 0;
    CData/*4:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__cnt;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__cnt = 0;
    SData/*15:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__low;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__low = 0;
    QData/*63:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__d;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__d = 0;
    CData/*2:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state;
    __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state = 0;
    CData/*6:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__row;
    __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__row = 0;
    CData/*4:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__col;
    __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__col = 0;
    CData/*2:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state;
    __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state = 0;
    CData/*6:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__row;
    __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__row = 0;
    CData/*4:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__col;
    __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__col = 0;
    CData/*2:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__state;
    __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__state = 0;
    CData/*4:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt;
    __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt = 0;
    CData/*4:0*/ __Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v0;
    __Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v0 = 0;
    QData/*47:0*/ __Vdlyvval__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v0;
    __Vdlyvval__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v0 = 0;
    CData/*0:0*/ __Vdlyvset__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v0;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v0 = 0;
    CData/*0:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__scaling;
    __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__scaling = 0;
    CData/*4:0*/ __Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v1;
    __Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v1 = 0;
    QData/*47:0*/ __Vdlyvval__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v1;
    __Vdlyvval__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v1 = 0;
    CData/*0:0*/ __Vdlyvset__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v1;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v1 = 0;
    CData/*2:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__stage;
    __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__stage = 0;
    CData/*4:0*/ __Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v2;
    __Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v2 = 0;
    QData/*47:0*/ __Vdlyvval__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v2;
    __Vdlyvval__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v2 = 0;
    CData/*0:0*/ __Vdlyvset__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v2;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v2 = 0;
    CData/*4:0*/ __Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v3;
    __Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v3 = 0;
    QData/*47:0*/ __Vdlyvval__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v3;
    __Vdlyvval__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v3 = 0;
    CData/*0:0*/ __Vdlyvset__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v3;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v3 = 0;
    SData/*11:0*/ __Vdlyvdim0__tb_matrix__DOT__dut__DOT__grid_ram__DOT__mem__v0;
    __Vdlyvdim0__tb_matrix__DOT__dut__DOT__grid_ram__DOT__mem__v0 = 0;
    QData/*47:0*/ __Vdlyvval__tb_matrix__DOT__dut__DOT__grid_ram__DOT__mem__v0;
    __Vdlyvval__tb_matrix__DOT__dut__DOT__grid_ram__DOT__mem__v0 = 0;
    CData/*0:0*/ __Vdlyvset__tb_matrix__DOT__dut__DOT__grid_ram__DOT__mem__v0;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__grid_ram__DOT__mem__v0 = 0;
    CData/*0:0*/ __Vdly__tb_matrix__DOT__dut__DOT__tr_valid;
    __Vdly__tb_matrix__DOT__dut__DOT__tr_valid = 0;
    SData/*11:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_train__DOT__t;
    __Vdly__tb_matrix__DOT__dut__DOT__u_train__DOT__t = 0;
    CData/*1:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_cp__DOT__state;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cp__DOT__state = 0;
    CData/*4:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_cp__DOT__n;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cp__DOT__n = 0;
    CData/*7:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_cp__DOT__j;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cp__DOT__j = 0;
    SData/*13:0*/ __Vdlyvdim0__tb_matrix__DOT__dut__DOT__tx_ram__DOT__mem__v0;
    __Vdlyvdim0__tb_matrix__DOT__dut__DOT__tx_ram__DOT__mem__v0 = 0;
    IData/*31:0*/ __Vdlyvval__tb_matrix__DOT__dut__DOT__tx_ram__DOT__mem__v0;
    __Vdlyvval__tb_matrix__DOT__dut__DOT__tx_ram__DOT__mem__v0 = 0;
    CData/*0:0*/ __Vdlyvset__tb_matrix__DOT__dut__DOT__tx_ram__DOT__mem__v0;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__tx_ram__DOT__mem__v0 = 0;
    CData/*1:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_demap__DOT__state;
    __Vdly__tb_matrix__DOT__dut__DOT__u_demap__DOT__state = 0;
    SData/*11:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_demap__DOT__idx;
    __Vdly__tb_matrix__DOT__dut__DOT__u_demap__DOT__idx = 0;
    IData/*31:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_ber__DOT__bits;
    __Vdly__tb_matrix__DOT__dut__DOT__u_ber__DOT__bits = 0;
    IData/*31:0*/ __Vdly__tb_matrix__DOT__dut__DOT__u_ber__DOT__errors;
    __Vdly__tb_matrix__DOT__dut__DOT__u_ber__DOT__errors = 0;
    IData/*31:0*/ __Vdly__tb_matrix__DOT__tx_cyc;
    __Vdly__tb_matrix__DOT__tx_cyc = 0;
    IData/*31:0*/ __Vdly__tb_matrix__DOT__rx_cyc;
    __Vdly__tb_matrix__DOT__rx_cyc = 0;
    IData/*31:0*/ __Vdly__tb_matrix__DOT__clip_tx;
    __Vdly__tb_matrix__DOT__clip_tx = 0;
    IData/*31:0*/ __Vdly__tb_matrix__DOT__clip_rx;
    __Vdly__tb_matrix__DOT__clip_rx = 0;
    IData/*31:0*/ __Vtemp_14;
    // Body
    __Vdlyvset__tb_matrix__DOT__dut__DOT__rx_ram__DOT__mem__v0 = 0U;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__l 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__l;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__u_cg__DOT__q_ram__DOT__mem__v0 = 0U;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__u_cg__DOT__r_ram__DOT__mem__v0 = 0U;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__tx_ram__DOT__mem__v0 = 0U;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__tap_ram__DOT__mem__v0 = 0U;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__ref_bit_ram__DOT__mem__v0 = 0U;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__grid_ram__DOT__mem__v0 = 0U;
    __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__v 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__v;
    __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__last 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__last;
    __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__first 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__first;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__u_cg__DOT__t_ram__DOT__mem__v0 = 0U;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__u_cg__DOT__p_ram__DOT__mem__v0 = 0U;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[0U] 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[0U];
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[1U] 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[1U];
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[2U] 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[2U];
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[3U] 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[3U];
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[4U] 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[4U];
    __Vdly__tb_matrix__DOT__tx_cyc = vlSelf->tb_matrix__DOT__tx_cyc;
    __Vdly__tb_matrix__DOT__dut__DOT__u_prbs__DOT__idx 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__idx;
    __Vdly__tb_matrix__DOT__dut__DOT__u_prbs__DOT__busy 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__busy;
    __Vdly__tb_matrix__DOT__dut__DOT__u_prbs__DOT__done 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__done;
    __Vdly__tb_matrix__DOT__dut__DOT__u_train__DOT__t 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_train__DOT__t;
    __Vdly__tb_matrix__DOT__dut__DOT__tr_valid = vlSelf->tb_matrix__DOT__dut__DOT__tr_valid;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__cnt 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__cnt;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__state 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__state;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__d 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__d;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__quot 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__quot;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__low 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__low;
    __Vdly__tb_matrix__DOT__rx_cyc = vlSelf->tb_matrix__DOT__rx_cyc;
    __Vdly__tb_matrix__DOT__dut__DOT__tx_len = vlSelf->tb_matrix__DOT__dut__DOT__tx_len;
    __Vdly__tb_matrix__DOT__dut__DOT__u_ber__DOT__errors 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__errors;
    __Vdly__tb_matrix__DOT__dut__DOT__u_ber__DOT__bits 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__bits;
    __Vdly__tb_matrix__DOT__dut__DOT__u_demap__DOT__idx 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__idx;
    __Vdly__tb_matrix__DOT__dut__DOT__u_demap__DOT__state 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__state;
    __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__row 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__row;
    __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__col 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__col;
    __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__i 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__i;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__v1 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__v1;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__run 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__run;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cp__DOT__n 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__n;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cp__DOT__state 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__state;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cp__DOT__j 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__j;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__o 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__o;
    __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__row 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__row;
    __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__col 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__col;
    __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state;
    __Vdly__tb_matrix__DOT__dut__DOT__u_sync__DOT__acc 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__acc;
    __Vdly__tb_matrix__DOT__dut__DOT__u_sync__DOT__d 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__d;
    __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__v 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__v;
    __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__run 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__run;
    __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__i 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__i;
    __Vdly__tb_matrix__DOT__dut__DOT__tstate = vlSelf->tb_matrix__DOT__dut__DOT__tstate;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__col_t 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__col_t;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__cnt 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__cnt;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__state 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__state;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__p 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__p;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__out 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__out;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__f 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__f;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__xa 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__xa;
    __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__scaling 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__scaling;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v0 = 0U;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v1 = 0U;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v2 = 0U;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v3 = 0U;
    __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__state 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__state;
    __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt;
    __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__stage 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__stage;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__v 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__v;
    __Vdly__tb_matrix__DOT__clip_rx = vlSelf->tb_matrix__DOT__clip_rx;
    __Vdly__tb_matrix__DOT__clip_tx = vlSelf->tb_matrix__DOT__clip_tx;
    __Vdly__tb_matrix__DOT__dut__DOT__est_count = vlSelf->tb_matrix__DOT__dut__DOT__est_count;
    __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__cnt 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__cnt;
    __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__scan 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__scan;
    __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__tap 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__tap;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v0 = 0U;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v1 = 0U;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v2 = 0U;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v3 = 0U;
    __Vdlyvset__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v4 = 0U;
    __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__state 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__sn 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__sn;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__cn 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__cn;
    __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__sn 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__sn;
    __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__cn 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__cn;
    __Vdly__tb_matrix__DOT__dut__DOT__cg_rounds = vlSelf->tb_matrix__DOT__dut__DOT__cg_rounds;
    __Vdly__tb_matrix__DOT__dut__DOT__cg_fail = vlSelf->tb_matrix__DOT__dut__DOT__cg_fail;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__go 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__go;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__state 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state;
    __Vdly__tb_matrix__DOT__dut__DOT__rstate = vlSelf->tb_matrix__DOT__dut__DOT__rstate;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cpr__DOT__ptr 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__ptr;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cpr__DOT__n 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__n;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cpr__DOT__m 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__m;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cpr__DOT__state 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__state;
    if (vlSelf->tb_matrix__DOT__rx_we) {
        vlSelf->tb_matrix__DOT__dut__DOT__rx_ram__DOT____Vlvbound_h2a968e02__0 
            = vlSelf->tb_matrix__DOT____Vcellinp__dut__rxw_wdata;
        if ((0x221fU >= (IData)(vlSelf->tb_matrix__DOT__addr))) {
            __Vdlyvval__tb_matrix__DOT__dut__DOT__rx_ram__DOT__mem__v0 
                = vlSelf->tb_matrix__DOT__dut__DOT__rx_ram__DOT____Vlvbound_h2a968e02__0;
            __Vdlyvset__tb_matrix__DOT__dut__DOT__rx_ram__DOT__mem__v0 = 1U;
            __Vdlyvdim0__tb_matrix__DOT__dut__DOT__rx_ram__DOT__mem__v0 
                = vlSelf->tb_matrix__DOT__addr;
        }
    }
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__l 
        = ((0x7eU & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__l) 
                     << 1U)) | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__l1));
    if (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__q_ram__a_we) {
        __Vdlyvval__tb_matrix__DOT__dut__DOT__u_cg__DOT__q_ram__DOT__mem__v0 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__q_ram__a_wdata;
        __Vdlyvset__tb_matrix__DOT__dut__DOT__u_cg__DOT__q_ram__DOT__mem__v0 = 1U;
        __Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_cg__DOT__q_ram__DOT__mem__v0 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__q_ram__a_addr;
    }
    if (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__r_ram__a_we) {
        __Vdlyvval__tb_matrix__DOT__dut__DOT__u_cg__DOT__r_ram__DOT__mem__v0 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__r_ram__a_wdata;
        __Vdlyvset__tb_matrix__DOT__dut__DOT__u_cg__DOT__r_ram__DOT__mem__v0 = 1U;
        __Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_cg__DOT__r_ram__DOT__mem__v0 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__r_ram__a_addr;
    }
    if (vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__tx_ram__a_we) {
        vlSelf->tb_matrix__DOT__dut__DOT__tx_ram__DOT____Vlvbound_h841c02ce__0 
            = vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__tx_ram__a_wdata;
        if ((0x21ffU >= (0x3fffU & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tx_len)))) {
            __Vdlyvval__tb_matrix__DOT__dut__DOT__tx_ram__DOT__mem__v0 
                = vlSelf->tb_matrix__DOT__dut__DOT__tx_ram__DOT____Vlvbound_h841c02ce__0;
            __Vdlyvset__tb_matrix__DOT__dut__DOT__tx_ram__DOT__mem__v0 = 1U;
            __Vdlyvdim0__tb_matrix__DOT__dut__DOT__tx_ram__DOT__mem__v0 
                = (0x3fffU & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tx_len));
        }
    }
    if (vlSelf->tb_matrix__DOT__dut__DOT__tap_we) {
        __Vdlyvval__tb_matrix__DOT__dut__DOT__tap_ram__DOT__mem__v0[0U] 
            = vlSelf->tb_matrix__DOT__dut__DOT__tap_wdata[0U];
        __Vdlyvval__tb_matrix__DOT__dut__DOT__tap_ram__DOT__mem__v0[1U] 
            = vlSelf->tb_matrix__DOT__dut__DOT__tap_wdata[1U];
        __Vdlyvval__tb_matrix__DOT__dut__DOT__tap_ram__DOT__mem__v0[2U] 
            = vlSelf->tb_matrix__DOT__dut__DOT__tap_wdata[2U];
        __Vdlyvset__tb_matrix__DOT__dut__DOT__tap_ram__DOT__mem__v0 = 1U;
        __Vdlyvdim0__tb_matrix__DOT__dut__DOT__tap_ram__DOT__mem__v0 
            = vlSelf->tb_matrix__DOT__dut__DOT__tap_waddr;
    }
    if (vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__ref_bit_ram__a_we) {
        __Vdlyvval__tb_matrix__DOT__dut__DOT__ref_bit_ram__DOT__mem__v0 
            = vlSelf->tb_matrix__DOT__dut__DOT__prbs_data;
        __Vdlyvset__tb_matrix__DOT__dut__DOT__ref_bit_ram__DOT__mem__v0 = 1U;
        __Vdlyvdim0__tb_matrix__DOT__dut__DOT__ref_bit_ram__DOT__mem__v0 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__idx;
    }
    __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__last 
        = ((0xeU & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__last) 
                    << 1U)) | ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__cnt) 
                               == (0x3ffU & (((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state))
                                               ? 0x200U
                                               : 0x10U) 
                                             - (IData)(1U)))));
    __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__first 
        = ((0xeU & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__first) 
                    << 1U)) | ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__cnt) 
                               == (3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state))));
    if (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__t_ram__a_we) {
        __Vdlyvval__tb_matrix__DOT__dut__DOT__u_cg__DOT__t_ram__DOT__mem__v0 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_wdata;
        __Vdlyvset__tb_matrix__DOT__dut__DOT__u_cg__DOT__t_ram__DOT__mem__v0 = 1U;
        __Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_cg__DOT__t_ram__DOT__mem__v0 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_waddr;
    }
    if (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__p_ram__a_we) {
        __Vdlyvval__tb_matrix__DOT__dut__DOT__u_cg__DOT__p_ram__DOT__mem__v0 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z;
        __Vdlyvset__tb_matrix__DOT__dut__DOT__u_cg__DOT__p_ram__DOT__mem__v0 = 1U;
        __Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_cg__DOT__p_ram__DOT__mem__v0 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__o;
    }
    if (vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__issue) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__cnt 
            = (0x3ffU & ((IData)(1U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__cnt)));
    }
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[0U] 
        = ((vlSelf->tb_matrix__DOT__tap_rdata[2U] << 0x10U) 
           | (vlSelf->tb_matrix__DOT__tap_rdata[1U] 
              >> 0x10U));
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[1U] 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[0U];
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[2U] 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[1U];
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[3U] 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[2U];
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[4U] 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[3U];
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__f 
        = ((0x7eU & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__f) 
                     << 1U)) | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__f1));
    vlSelf->tb_matrix__DOT__dut__DOT__txr_rdata = vlSelf->tb_matrix__DOT__dut__DOT__tx_ram__DOT__mem
        [0U];
    vlSelf->tb_matrix__DOT__dut__DOT__ref_rdata = vlSelf->tb_matrix__DOT__dut__DOT__ref_bit_ram__DOT__mem
        [vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__idx];
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__aq 
        = ((QData)((IData)((0xffffffU & (IData)((vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_alu__a 
                                                 >> 0x18U))))) 
           << 0x10U);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__ai 
        = ((QData)((IData)((0xffffffU & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_alu__a)))) 
           << 0x10U);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__pq 
        = (0x1ffffffffffffffULL & VL_MULS_QQQ(57, (0x1ffffffffffffffULL 
                                                   & VL_EXTENDS_QQ(57,33, (QData)((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_alu__k)))), 
                                              (0x1ffffffffffffffULL 
                                               & VL_EXTENDS_QI(57,24, 
                                                               (0xffffffU 
                                                                & (IData)(
                                                                          (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_alu__b 
                                                                           >> 0x18U)))))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__pi 
        = (0x1ffffffffffffffULL & VL_MULS_QQQ(57, (0x1ffffffffffffffULL 
                                                   & VL_EXTENDS_QQ(57,33, (QData)((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_alu__k)))), 
                                              (0x1ffffffffffffffULL 
                                               & VL_EXTENDS_QI(57,24, 
                                                               (0xffffffU 
                                                                & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_alu__b))))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__q_q 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__q_ram__DOT__mem
        [vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__i];
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__r_q 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__r_ram__DOT__mem
        [vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__i];
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__cb 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__c0;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__cp 
        = (0x1fffffffU & ((0x1fffffffU & (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__c0 
                                          - vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__c1)) 
                          * (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__cf)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__sb 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__s0;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__sp 
        = (0x1fffffffU & ((0x1fffffffU & (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__s0 
                                          - vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__s1)) 
                          * (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__sf)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__cb 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__c0;
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__cp 
        = (0x1fffffffU & ((0x1fffffffU & (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__c0 
                                          - vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__c1)) 
                          * (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__cf)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__sb 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__s0;
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__sp 
        = (0x1fffffffU & ((0x1fffffffU & (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__s0 
                                          - vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__s1)) 
                          * (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__sf)));
    vlSelf->tb_matrix__DOT__dut__DOT__map_valid = (
                                                   (1U 
                                                    & (~ (IData)(vlSelf->tb_matrix__DOT__rst))) 
                                                   && (IData)(vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__ref_bit_ram__a_we));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__s 
        = (9U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__z5 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__z4;
    __Vdly__tb_matrix__DOT__dut__DOT__u_prbs__DOT__done = 0U;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__t_q 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__t_ram__DOT__mem
        [vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__xa7];
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__p3 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__p2;
    if ((1U & (~ ((IData)(vlSelf->tb_matrix__DOT__rst) 
                  | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__go_tx))))) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__got 
            = ((2U & ((IData)((vlSelf->tb_matrix__DOT__dut__DOT__grid_b 
                               >> 0x2fU)) << 1U)) | 
               (1U & (IData)((vlSelf->tb_matrix__DOT__dut__DOT__grid_b 
                              >> 0x17U))));
    }
    __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__sn 
        = ((2U & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__sn) 
                  << 1U)) | (1U & (((vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__ph 
                                     - (IData)(0x40000000U)) 
                                    >> 0x1fU) ^ ((vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__ph 
                                                  - (IData)(0x40000000U)) 
                                                 >> 0x1eU))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__s 
        = (0x3ffffU & ((2U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__sn))
                        ? (- vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__sv)
                        : vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__sv));
    __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__cn 
        = ((2U & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__cn) 
                  << 1U)) | (1U & VL_REDXOR_32((0xc0000000U 
                                                & vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__ph))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__c 
        = (0x3ffffU & ((2U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__cn))
                        ? (- vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__cv)
                        : vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__cv));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__p_qs 
        = (0x3ffffffffULL & VL_MULS_QQQ(34, (0x3ffffffffULL 
                                             & VL_EXTENDS_QI(34,16, 
                                                             (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[4U] 
                                                              >> 0x10U))), 
                                        (0x3ffffffffULL 
                                         & VL_EXTENDS_QI(34,18, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__s6))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__p_ic 
        = (0x3ffffffffULL & VL_MULS_QQQ(34, (0x3ffffffffULL 
                                             & VL_EXTENDS_QI(34,16, 
                                                             (0xffffU 
                                                              & vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[4U]))), 
                                        (0x3ffffffffULL 
                                         & VL_EXTENDS_QI(34,18, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__c6))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__p_qc 
        = (0x3ffffffffULL & VL_MULS_QQQ(34, (0x3ffffffffULL 
                                             & VL_EXTENDS_QI(34,16, 
                                                             (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[4U] 
                                                              >> 0x10U))), 
                                        (0x3ffffffffULL 
                                         & VL_EXTENDS_QI(34,18, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__c6))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__p_is 
        = (0x3ffffffffULL & VL_MULS_QQQ(34, (0x3ffffffffULL 
                                             & VL_EXTENDS_QI(34,16, 
                                                             (0xffffU 
                                                              & vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[4U]))), 
                                        (0x3ffffffffULL 
                                         & VL_EXTENDS_QI(34,18, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__s6))));
    if (((IData)(vlSelf->tb_matrix__DOT__rst) | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__go_tx))) {
        __Vdly__tb_matrix__DOT__tx_cyc = 0U;
        vlSelf->tb_matrix__DOT__tx_cyc = __Vdly__tb_matrix__DOT__tx_cyc;
        __Vdly__tb_matrix__DOT__rx_cyc = 0U;
        vlSelf->tb_matrix__DOT__rx_cyc = __Vdly__tb_matrix__DOT__rx_cyc;
        __Vdly__tb_matrix__DOT__dut__DOT__tx_len = 0U;
        vlSelf->tb_matrix__DOT__dut__DOT__tx_len = __Vdly__tb_matrix__DOT__dut__DOT__tx_len;
        __Vdly__tb_matrix__DOT__dut__DOT__u_ber__DOT__bits = 0U;
        __Vdly__tb_matrix__DOT__dut__DOT__u_ber__DOT__errors = 0U;
    } else {
        __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__38__en 
            = (0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tstate));
        __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__38__c 
            = vlSelf->tb_matrix__DOT__tx_cyc;
        __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__38__Vfuncout 
            = (((IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__38__en) 
                & (0xffffffffU != __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__38__c))
                ? ((IData)(1U) + __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__38__c)
                : __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__38__c);
        __Vdly__tb_matrix__DOT__tx_cyc = __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__38__Vfuncout;
        vlSelf->tb_matrix__DOT__tx_cyc = __Vdly__tb_matrix__DOT__tx_cyc;
        __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__39__en 
            = (0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate));
        __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__39__c 
            = vlSelf->tb_matrix__DOT__rx_cyc;
        __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__39__Vfuncout 
            = (((IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__39__en) 
                & (0xffffffffU != __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__39__c))
                ? ((IData)(1U) + __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__39__c)
                : __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__39__c);
        __Vdly__tb_matrix__DOT__rx_cyc = __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__39__Vfuncout;
        vlSelf->tb_matrix__DOT__rx_cyc = __Vdly__tb_matrix__DOT__rx_cyc;
        if (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__q_valid) 
             | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tr_valid))) {
            __Vdly__tb_matrix__DOT__dut__DOT__tx_len 
                = (0xffffU & ((IData)(1U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tx_len)));
        }
        vlSelf->tb_matrix__DOT__dut__DOT__tx_len = __Vdly__tb_matrix__DOT__dut__DOT__tx_len;
        if (vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__pending) {
            __Vdly__tb_matrix__DOT__dut__DOT__u_ber__DOT__bits 
                = ((0xfffffffdU < vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__bits)
                    ? 0xffffffffU : ((IData)(2U) + vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__bits));
            __Vdly__tb_matrix__DOT__dut__DOT__u_ber__DOT__errors 
                = ((vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__errors 
                    > ((IData)(0xffffffffU) - (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__wrong)))
                    ? 0xffffffffU : (vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__errors 
                                     + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__wrong)));
        }
    }
    vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__bits 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_ber__DOT__bits;
    vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__errors 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_ber__DOT__errors;
    if (vlSelf->tb_matrix__DOT__rst) {
        __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__v = 0U;
        __Vdly__tb_matrix__DOT__dut__DOT__u_demap__DOT__state = 0U;
        __Vdly__tb_matrix__DOT__dut__DOT__u_demap__DOT__idx = 0U;
        __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state = 0U;
        __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__row = 0U;
        __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__col = 0U;
        vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__row 
            = __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__row;
        vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__col 
            = __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__col;
        __Vdly__tb_matrix__DOT__dut__DOT__u_cp__DOT__state = 0U;
        __Vdly__tb_matrix__DOT__dut__DOT__u_cp__DOT__n = 0U;
        __Vdly__tb_matrix__DOT__dut__DOT__u_cp__DOT__j = 0U;
        __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__run = 0U;
        __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__v1 = 0U;
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__run 
            = __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__run;
        __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state = 0U;
        __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__row = 0U;
        __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__col = 0U;
    } else {
        __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__v 
            = ((0xeU & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__v) 
                        << 1U)) | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__issue));
        if ((0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__state))) {
            if (((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate)) 
                 & (4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state)))) {
                __Vdly__tb_matrix__DOT__dut__DOT__u_demap__DOT__idx = 0U;
                __Vdly__tb_matrix__DOT__dut__DOT__u_demap__DOT__state = 1U;
            }
        } else if ((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__state))) {
            __Vdly__tb_matrix__DOT__dut__DOT__u_demap__DOT__state = 2U;
        } else if ((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__state))) {
            if ((0xfffU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__idx))) {
                __Vdly__tb_matrix__DOT__dut__DOT__u_demap__DOT__state = 3U;
            } else {
                __Vdly__tb_matrix__DOT__dut__DOT__u_demap__DOT__idx 
                    = (0xfffU & ((IData)(1U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__idx)));
                __Vdly__tb_matrix__DOT__dut__DOT__u_demap__DOT__state = 1U;
            }
        } else {
            __Vdly__tb_matrix__DOT__dut__DOT__u_demap__DOT__state = 0U;
        }
        if ((4U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state))) {
            __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state = 0U;
        } else if ((2U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state))) {
            if ((1U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state))) {
                if (vlSelf->tb_matrix__DOT__dut__DOT__t_sv) {
                    __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__col 
                        = (0x1fU & ((IData)(1U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__col)));
                    if ((0x1fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__col))) {
                        __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__row 
                            = (0x7fU & ((IData)(1U) 
                                        + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__row)));
                        __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state 
                            = ((0x7fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__row))
                                ? 4U : 1U);
                    }
                }
            } else if (((0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate)) 
                        & (0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__state)))) {
                __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__col 
                    = (0x1fU & ((IData)(1U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__col)));
                __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state 
                    = ((0x1fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__col))
                        ? 3U : 1U);
            }
        } else if ((1U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state))) {
            __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state = 2U;
        } else if (vlSelf->tb_matrix__DOT__dut__DOT__fill_done) {
            __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__row = 0U;
            __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__col = 0U;
            __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state = 1U;
        }
        vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__row 
            = __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__row;
        vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__col 
            = __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__col;
        if ((0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__state))) {
            if ((((~ (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tx_tr)) 
                  & (IData)(vlSelf->tb_matrix__DOT__dut__DOT____VdfgTmp_h3de7db6f__0)) 
                 | ((5U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tstate)) 
                    & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tr_done)))) {
                __Vdly__tb_matrix__DOT__dut__DOT__u_cp__DOT__n = 0U;
                __Vdly__tb_matrix__DOT__dut__DOT__u_cp__DOT__j = 0U;
                __Vdly__tb_matrix__DOT__dut__DOT__u_cp__DOT__state = 1U;
            }
        } else if ((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__state))) {
            __Vdly__tb_matrix__DOT__dut__DOT__u_cp__DOT__state = 2U;
        } else if ((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__state))) {
            __Vdly__tb_matrix__DOT__dut__DOT__u_cp__DOT__state = 1U;
            if (vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__last_j) {
                __Vdly__tb_matrix__DOT__dut__DOT__u_cp__DOT__n 
                    = (0x1fU & ((IData)(1U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__n)));
                __Vdly__tb_matrix__DOT__dut__DOT__u_cp__DOT__j = 0U;
                if ((0x1fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__n))) {
                    __Vdly__tb_matrix__DOT__dut__DOT__u_cp__DOT__state = 3U;
                }
            } else {
                __Vdly__tb_matrix__DOT__dut__DOT__u_cp__DOT__j 
                    = (0xffU & ((IData)(1U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__j)));
            }
        } else {
            __Vdly__tb_matrix__DOT__dut__DOT__u_cp__DOT__state = 0U;
        }
        __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__v1 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__run;
        if (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__go) 
             & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__is_pass))) {
            __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__run = 1U;
            __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__i = 0U;
            __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__o = 0U;
        } else {
            if (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__run) {
                __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__i 
                    = (0xfffU & ((IData)(1U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__i)));
                if ((0xfffU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__i))) {
                    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__run = 0U;
                }
            }
            if (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z_we) {
                __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__o 
                    = (0xfffU & ((IData)(1U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__o)));
            }
        }
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__run 
            = __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__run;
        if ((4U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state))) {
            __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state = 0U;
        } else if ((2U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state))) {
            if ((1U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state))) {
                if (vlSelf->tb_matrix__DOT__dut__DOT__r_sv) {
                    __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__col 
                        = (0x1fU & ((IData)(1U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__col)));
                    if ((0x1fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__col))) {
                        __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__row 
                            = (0x7fU & ((IData)(1U) 
                                        + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__row)));
                        __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state 
                            = ((0x7fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__row))
                                ? 4U : 1U);
                    }
                }
            } else if (((0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__state)) 
                        & (0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate)))) {
                __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__col 
                    = (0x1fU & ((IData)(1U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__col)));
                __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state 
                    = ((0x1fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__col))
                        ? 3U : 1U);
            }
        } else if ((1U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state))) {
            __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state = 2U;
        } else if ((((IData)(vlSelf->tb_matrix__DOT__dut__DOT____VdfgTmp_h1b1d9674__0) 
                     & (0U == (3U & vlSelf->tb_matrix__DOT__mode))) 
                    | ((5U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate)) 
                       & ((~ (IData)(vlSelf->tb_matrix__DOT__dut__DOT__cg_fail)) 
                          & (0xdU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state)))))) {
            __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__row = 0U;
            __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__col = 0U;
            __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state = 1U;
        }
    }
    vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__row 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__row;
    vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__col 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__col;
    if (((IData)(vlSelf->tb_matrix__DOT__rst) | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__go_tx))) {
        __Vdly__tb_matrix__DOT__clip_rx = 0U;
        vlSelf->tb_matrix__DOT__clip_rx = __Vdly__tb_matrix__DOT__clip_rx;
        __Vdly__tb_matrix__DOT__clip_tx = 0U;
    } else {
        __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__41__en 
            = ((0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate)) 
               & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__fft_sat));
        __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__41__c 
            = vlSelf->tb_matrix__DOT__clip_rx;
        __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__41__Vfuncout 
            = (((IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__41__en) 
                & (0xffffffffU != __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__41__c))
                ? ((IData)(1U) + __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__41__c)
                : __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__41__c);
        __Vdly__tb_matrix__DOT__clip_rx = __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__41__Vfuncout;
        vlSelf->tb_matrix__DOT__clip_rx = __Vdly__tb_matrix__DOT__clip_rx;
        __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__40__en 
            = ((0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tstate)) 
               & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__q_clip) 
                  | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__fft_sat)));
        __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__40__c 
            = vlSelf->tb_matrix__DOT__clip_tx;
        __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__40__Vfuncout 
            = (((IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__40__en) 
                & (0xffffffffU != __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__40__c))
                ? ((IData)(1U) + __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__40__c)
                : __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__40__c);
        __Vdly__tb_matrix__DOT__clip_tx = __Vfunc_tb_matrix__DOT__dut__DOT__u_perf__DOT__bump__40__Vfuncout;
    }
    vlSelf->tb_matrix__DOT__clip_tx = __Vdly__tb_matrix__DOT__clip_tx;
    if (vlSelf->tb_matrix__DOT__rst) {
        __Vdly__tb_matrix__DOT__dut__DOT__tstate = 0U;
        vlSelf->tb_matrix__DOT__dut__DOT__tstate = __Vdly__tb_matrix__DOT__dut__DOT__tstate;
        __Vdly__tb_matrix__DOT__dut__DOT__u_cpr__DOT__state = 0U;
        __Vdly__tb_matrix__DOT__dut__DOT__u_cpr__DOT__m = 0U;
        __Vdly__tb_matrix__DOT__dut__DOT__u_cpr__DOT__n = 0U;
    } else {
        if ((4U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tstate))) {
            if ((2U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tstate))) {
                __Vdly__tb_matrix__DOT__dut__DOT__tstate = 0U;
            } else if ((1U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tstate))) {
                if (vlSelf->tb_matrix__DOT__dut__DOT__tr_done) {
                    __Vdly__tb_matrix__DOT__dut__DOT__tstate = 3U;
                }
            } else {
                __Vdly__tb_matrix__DOT__dut__DOT__tstate = 0U;
            }
        } else if ((2U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tstate))) {
            if ((1U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tstate))) {
                if (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__q_valid) 
                     & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__q_eof))) {
                    __Vdly__tb_matrix__DOT__dut__DOT__tstate = 4U;
                }
            } else if ((4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state))) {
                __Vdly__tb_matrix__DOT__dut__DOT__tstate 
                    = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__tx_tr)
                        ? 5U : 3U);
            }
        } else if ((1U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tstate))) {
            if (vlSelf->tb_matrix__DOT__dut__DOT__fill_done) {
                __Vdly__tb_matrix__DOT__dut__DOT__tstate = 2U;
            }
        } else if (vlSelf->tb_matrix__DOT__dut__DOT__go_tx) {
            __Vdly__tb_matrix__DOT__dut__DOT__tstate = 1U;
        }
        vlSelf->tb_matrix__DOT__dut__DOT__tstate = __Vdly__tb_matrix__DOT__dut__DOT__tstate;
        if ((0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__state))) {
            if ((((IData)(vlSelf->tb_matrix__DOT__dut__DOT____VdfgTmp_h4ccaf9d3__0) 
                  & ((0xffffU != (IData)(vlSelf->tb_matrix__DOT____Vcellinp__dut__rx_timing)) 
                     & (2U != (3U & vlSelf->tb_matrix__DOT__mode)))) 
                 | (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__synced) 
                     & (2U != (3U & vlSelf->tb_matrix__DOT__mode))) 
                    | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__measured)))) {
                __Vdly__tb_matrix__DOT__dut__DOT__u_cpr__DOT__m = 0U;
                __Vdly__tb_matrix__DOT__dut__DOT__u_cpr__DOT__n = 0U;
                __Vdly__tb_matrix__DOT__dut__DOT__u_cpr__DOT__ptr 
                    = (0xffffU & ((IData)(0x10U) + 
                                  (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__measured)
                                     ? (IData)(vlSelf->tb_matrix__DOT__sync_offset)
                                     : ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__synced)
                                         ? (IData)(vlSelf->tb_matrix__DOT__dut__DOT__fs_offset)
                                         : (IData)(vlSelf->tb_matrix__DOT____Vcellinp__dut__rx_timing))) 
                                   + ((1U & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__measured) 
                                             | ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__synced) 
                                                | vlSelf->tb_matrix__DOT__train)))
                                       ? 0x1000U : 0U))));
                __Vdly__tb_matrix__DOT__dut__DOT__u_cpr__DOT__state = 1U;
            }
        } else if ((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__state))) {
            __Vdly__tb_matrix__DOT__dut__DOT__u_cpr__DOT__state = 2U;
        } else if ((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__state))) {
            __Vdly__tb_matrix__DOT__dut__DOT__u_cpr__DOT__state = 1U;
            __Vdly__tb_matrix__DOT__dut__DOT__u_cpr__DOT__m 
                = (0x7fU & ((IData)(1U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__m)));
            if ((0x7fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__m))) {
                __Vdly__tb_matrix__DOT__dut__DOT__u_cpr__DOT__ptr 
                    = (0xffffU & ((IData)(0x11U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__ptr)));
                __Vdly__tb_matrix__DOT__dut__DOT__u_cpr__DOT__n 
                    = (0x1fU & ((IData)(1U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__n)));
                if ((0x1fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__n))) {
                    __Vdly__tb_matrix__DOT__dut__DOT__u_cpr__DOT__state = 3U;
                }
            } else {
                __Vdly__tb_matrix__DOT__dut__DOT__u_cpr__DOT__ptr 
                    = (0xffffU & ((IData)(1U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__ptr)));
            }
        } else {
            __Vdly__tb_matrix__DOT__dut__DOT__u_cpr__DOT__state = 0U;
        }
    }
    vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__ptr 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cpr__DOT__ptr;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__m 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cpr__DOT__m;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__n 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cpr__DOT__n;
    if (__Vdlyvset__tb_matrix__DOT__dut__DOT__tx_ram__DOT__mem__v0) {
        vlSelf->tb_matrix__DOT__dut__DOT__tx_ram__DOT__mem[__Vdlyvdim0__tb_matrix__DOT__dut__DOT__tx_ram__DOT__mem__v0] 
            = __Vdlyvval__tb_matrix__DOT__dut__DOT__tx_ram__DOT__mem__v0;
    }
    if (__Vdlyvset__tb_matrix__DOT__dut__DOT__ref_bit_ram__DOT__mem__v0) {
        vlSelf->tb_matrix__DOT__dut__DOT__ref_bit_ram__DOT__mem[__Vdlyvdim0__tb_matrix__DOT__dut__DOT__ref_bit_ram__DOT__mem__v0] 
            = __Vdlyvval__tb_matrix__DOT__dut__DOT__ref_bit_ram__DOT__mem__v0;
    }
    if (__Vdlyvset__tb_matrix__DOT__dut__DOT__u_cg__DOT__q_ram__DOT__mem__v0) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__q_ram__DOT__mem[__Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_cg__DOT__q_ram__DOT__mem__v0] 
            = __Vdlyvval__tb_matrix__DOT__dut__DOT__u_cg__DOT__q_ram__DOT__mem__v0;
    }
    if (__Vdlyvset__tb_matrix__DOT__dut__DOT__u_cg__DOT__r_ram__DOT__mem__v0) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__r_ram__DOT__mem[__Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_cg__DOT__r_ram__DOT__mem__v0] 
            = __Vdlyvval__tb_matrix__DOT__dut__DOT__u_cg__DOT__r_ram__DOT__mem__v0;
    }
    if ((1U & (~ (IData)(vlSelf->tb_matrix__DOT__rst)))) {
        if (vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__busy) {
            if (vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__summed) {
                vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__cnt = 0U;
            }
        } else if (vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__u_sync__start) {
            vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__cnt = 0U;
        }
        if ((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__state))) {
            vlSelf->tb_matrix__DOT__dut__DOT__u_quant__DOT__m_sof 
                = ((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__state)) 
                   & ((0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__n)) 
                      & (0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__j))));
            vlSelf->tb_matrix__DOT__dut__DOT__q_data 
                = ((vlSelf->tb_matrix__DOT__dut__DOT__u_quant__DOT__q 
                    << 0x10U) | (0xffffU & vlSelf->tb_matrix__DOT__dut__DOT__u_quant__DOT__i));
        }
        if (vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__ref_bit_ram__a_we) {
            vlSelf->tb_matrix__DOT__dut__DOT__map_data 
                = (((QData)((IData)(((2U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__prbs_data))
                                      ? 0xfe0000U : 0x20000U))) 
                    << 0x18U) | (QData)((IData)(((1U 
                                                  & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__prbs_data))
                                                  ? 0xfe0000U
                                                  : 0x20000U))));
            vlSelf->tb_matrix__DOT__dut__DOT__map_index 
                = vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__idx;
        }
    }
    if (vlSelf->tb_matrix__DOT__rst) {
        vlSelf->tb_matrix__DOT__dut__DOT__tap_bad = 0xfU;
        __Vdly__tb_matrix__DOT__dut__DOT__u_prbs__DOT__busy = 0U;
        __Vdly__tb_matrix__DOT__dut__DOT__u_prbs__DOT__idx = 0U;
    } else {
        if (vlSelf->tb_matrix__DOT__dut__DOT__tap_we) {
            vlSelf->tb_matrix__DOT__dut__DOT__tap_bad 
                = (((~ ((IData)(1U) << (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tap_waddr))) 
                    & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tap_bad)) 
                   | (0xfU & ((0x10U < (0xffffU & vlSelf->tb_matrix__DOT__dut__DOT__tap_wdata[0U])) 
                              << (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tap_waddr))));
        }
        if (vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__done) {
            __Vdly__tb_matrix__DOT__dut__DOT__u_prbs__DOT__busy = 0U;
        } else if (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__go_tx) 
                    & (~ (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__busy)))) {
            vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__s 
                = vlSelf->tb_matrix__DOT__seed;
            __Vdly__tb_matrix__DOT__dut__DOT__u_prbs__DOT__idx = 0U;
            __Vdly__tb_matrix__DOT__dut__DOT__u_prbs__DOT__busy = 1U;
        } else if (vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__ref_bit_ram__a_we) {
            __Vfunc_tb_matrix__DOT__dut__DOT__u_prbs__DOT__step__1__x 
                = vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__s1;
            __Vdly__tb_matrix__DOT__dut__DOT__u_prbs__DOT__idx 
                = (0xfffU & ((IData)(1U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__idx)));
            __Vfunc_tb_matrix__DOT__dut__DOT__u_prbs__DOT__step__1__Vfuncout 
                = (VL_SHIFTR_III(32,32,32, __Vfunc_tb_matrix__DOT__dut__DOT__u_prbs__DOT__step__1__x, 1U) 
                   ^ ((1U & __Vfunc_tb_matrix__DOT__dut__DOT__u_prbs__DOT__step__1__x)
                       ? 0x80200003U : 0U));
            vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__s 
                = __Vfunc_tb_matrix__DOT__dut__DOT__u_prbs__DOT__step__1__Vfuncout;
            if ((0xfffU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__idx))) {
                __Vdly__tb_matrix__DOT__dut__DOT__u_prbs__DOT__done = 1U;
            }
        }
    }
    vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__idx 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_prbs__DOT__idx;
    vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__done 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_prbs__DOT__done;
    vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__busy 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_prbs__DOT__busy;
    if (__Vdlyvset__tb_matrix__DOT__dut__DOT__u_cg__DOT__t_ram__DOT__mem__v0) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__t_ram__DOT__mem[__Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_cg__DOT__t_ram__DOT__mem__v0] 
            = __Vdlyvval__tb_matrix__DOT__dut__DOT__u_cg__DOT__t_ram__DOT__mem__v0;
    }
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__sn 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__sn;
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__cn 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__cn;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[0U] 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[0U];
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[1U] 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[1U];
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[2U] 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[2U];
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[3U] 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[3U];
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[4U] 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g[4U];
    if (((IData)(vlSelf->tb_matrix__DOT__rst) | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__go_tx))) {
        vlSelf->tb_matrix__DOT__iters = 0U;
    } else {
        if (vlSelf->tb_matrix__DOT__dut__DOT__go_rx) {
            vlSelf->tb_matrix__DOT__iters = 0U;
        }
        if (((5U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate)) 
             & (0xdU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state)))) {
            vlSelf->tb_matrix__DOT__iters = vlSelf->tb_matrix__DOT__dut__DOT__cg_rounds;
        }
    }
    if (vlSelf->tb_matrix__DOT__rst) {
        __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__state = 0U;
        __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__go = 0U;
    } else {
        __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__go = 0U;
        if ((((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_sat) 
              | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z_sat)) 
             | (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__is_div) 
                 & (2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__state))) 
                & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__div_err)))) {
            __Vdly__tb_matrix__DOT__dut__DOT__cg_fail = 1U;
        }
        if ((0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))) {
            if (((IData)(vlSelf->tb_matrix__DOT__dut__DOT____VdfgTmp_h1b1d9674__0) 
                 & (0U != (3U & vlSelf->tb_matrix__DOT__mode)))) {
                __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__state = 1U;
                __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__go = 1U;
                __Vdly__tb_matrix__DOT__dut__DOT__cg_rounds = 0U;
                __Vdly__tb_matrix__DOT__dut__DOT__cg_fail = 0U;
            }
        } else if ((1U & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__is_chan)
                           ? (3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__state))
                           : ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__is_pass)
                               ? (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__pass_done)
                               : ((~ (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__is_div)) 
                                  | (2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__state))))))) {
            __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__go = 1U;
            if ((8U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))) {
                if ((4U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))) {
                    if ((2U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))) {
                        __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__state = 0U;
                        __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__go = 0U;
                    } else if ((1U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))) {
                        __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__state = 0U;
                        __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__go = 0U;
                    } else {
                        __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__state = 4U;
                    }
                } else if ((2U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))) {
                    if ((1U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))) {
                        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__rho 
                            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__acc;
                        __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__state 
                            = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__div_err)
                                ? 0xdU : 0xcU);
                    } else {
                        __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__state 
                            = ((((IData)(vlSelf->tb_matrix__DOT__dut__DOT__cg_fail) 
                                 | VL_LTES_IQQ(64, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__acc, 
                                               VL_SHIFTRS_QQI(64,64,32, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__rho0, 0x14U))) 
                                | ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__cg_rounds) 
                                   == (0xffU & vlSelf->tb_matrix__DOT__max_iters)))
                                ? 0xdU : 0xbU);
                    }
                } else if ((1U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))) {
                    __Vdly__tb_matrix__DOT__dut__DOT__cg_rounds 
                        = (0xffU & ((IData)(1U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__cg_rounds)));
                    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__state = 0xaU;
                } else {
                    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__state = 9U;
                }
            } else if ((4U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))) {
                __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__state 
                    = ((2U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))
                        ? ((1U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))
                            ? ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__div_err)
                                ? 0xdU : 8U) : 7U) : 
                       ((1U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))
                         ? 6U : 5U));
            } else if ((2U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))) {
                if ((1U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))) {
                    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__rho 
                        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__acc;
                    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__rho0 
                        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__acc;
                    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__state 
                        = (((0ULL == vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__acc) 
                            | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__cg_fail))
                            ? 0xdU : 4U);
                } else {
                    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__state = 3U;
                }
            } else if ((1U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))) {
                __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__state = 2U;
            } else {
                __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__state = 0U;
                __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__go = 0U;
            }
        }
    }
    vlSelf->tb_matrix__DOT__dut__DOT__cg_rounds = __Vdly__tb_matrix__DOT__dut__DOT__cg_rounds;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__l1 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__last_tap;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_wdata 
        = (((QData)((IData)((0xffffffU & vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__yq))) 
            << 0x18U) | (QData)((IData)((0xffffffU 
                                         & vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__yi))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__pending 
        = ((1U & (~ ((IData)(vlSelf->tb_matrix__DOT__rst) 
                     | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__go_tx)))) 
           && (2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__state)));
    vlSelf->tb_matrix__DOT__dut__DOT__q_valid = ((1U 
                                                  & (~ (IData)(vlSelf->tb_matrix__DOT__rst))) 
                                                 && (2U 
                                                     == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__state)));
    vlSelf->tb_matrix__DOT__dut__DOT__tr_done = 0U;
    vlSelf->tb_matrix__DOT__dut__DOT__q_clip = 0U;
    if ((1U & (~ (IData)(vlSelf->tb_matrix__DOT__rst)))) {
        if ((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__state))) {
            vlSelf->tb_matrix__DOT__dut__DOT__q_eof 
                = ((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__state)) 
                   & ((0x1fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__n)) 
                      & (0x8fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__j))));
            vlSelf->tb_matrix__DOT__dut__DOT__q_clip 
                = (1U & ((vlSelf->tb_matrix__DOT__dut__DOT__u_quant__DOT__i 
                          | vlSelf->tb_matrix__DOT__dut__DOT__u_quant__DOT__q) 
                         >> 0x10U));
        }
    }
    vlSelf->tb_matrix__DOT__dut__DOT__fft_sat = 0U;
    if (vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__grid_ram__a_we) {
        __Vdlyvval__tb_matrix__DOT__dut__DOT__grid_ram__DOT__mem__v0 
            = vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__grid_ram__a_wdata;
        __Vdlyvset__tb_matrix__DOT__dut__DOT__grid_ram__DOT__mem__v0 = 1U;
        __Vdlyvdim0__tb_matrix__DOT__dut__DOT__grid_ram__DOT__mem__v0 
            = vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__grid_ram__a_addr;
    }
    if (vlSelf->tb_matrix__DOT__rst) {
        __Vdly__tb_matrix__DOT__dut__DOT__tr_valid = 0U;
    } else if (vlSelf->tb_matrix__DOT__dut__DOT__u_train__DOT__busy) {
        if (vlSelf->tb_matrix__DOT__dut__DOT__tr_valid) {
            __Vdly__tb_matrix__DOT__dut__DOT__u_train__DOT__t 
                = (0xfffU & ((IData)(1U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_train__DOT__t)));
            if ((0xfffU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_train__DOT__t))) {
                __Vdly__tb_matrix__DOT__dut__DOT__tr_valid = 0U;
                vlSelf->tb_matrix__DOT__dut__DOT__tr_done = 1U;
            }
        }
    } else if (((IData)(vlSelf->tb_matrix__DOT__dut__DOT____VdfgTmp_h3de7db6f__0) 
                & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tx_tr))) {
        __Vdly__tb_matrix__DOT__dut__DOT__tr_valid = 1U;
        __Vdly__tb_matrix__DOT__dut__DOT__u_train__DOT__t = 0U;
    }
    if (vlSelf->tb_matrix__DOT__rst) {
        __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__state = 0U;
        __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt = 0U;
    } else if ((4U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__state))) {
        if ((2U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__state))) {
            __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__state = 0U;
        } else if ((1U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__state))) {
            __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__state = 0U;
        } else if (((0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))
                     ? (3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state))
                     : (3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state)))) {
            __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt 
                = (0x1fU & ((IData)(1U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt)));
            if (vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__last_word) {
                __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__state = 0U;
                __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt = 0U;
            }
        }
    } else if ((2U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__state))) {
        if ((1U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__state))) {
            __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__state = 1U;
            __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt 
                = (0x1fU & ((IData)(1U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt)));
            if (vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__scaling) {
                __Vdlyvval__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v0 
                    = (((QData)((IData)((0xffffffU 
                                         & vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ti))) 
                        << 0x18U) | (QData)((IData)(
                                                    (0xffffffU 
                                                     & vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__tr))));
                __Vdlyvset__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v0 = 1U;
                __Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v0 
                    = vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ia;
                vlSelf->tb_matrix__DOT__dut__DOT__fft_sat 
                    = (1U & ((vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__tr 
                              | vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ti) 
                             >> 0x18U));
                if (vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__last_word) {
                    __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__scaling = 0U;
                    __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt = 0U;
                }
            } else {
                __Vdlyvval__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v1 
                    = (((QData)((IData)((0xffffffU 
                                         & vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__xi))) 
                        << 0x18U) | (QData)((IData)(
                                                    (0xffffffU 
                                                     & vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__xr))));
                __Vdlyvset__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v1 = 1U;
                __Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v1 
                    = vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ia;
                vlSelf->tb_matrix__DOT__dut__DOT__fft_sat 
                    = (1U & ((((((vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__tr 
                                  | vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ti) 
                                 | vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__xr) 
                                | vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__xi) 
                               | vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__yr) 
                              | vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__yi) 
                             >> 0x18U));
                if (vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__last_bfly) {
                    __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__stage 
                        = (7U & ((IData)(1U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__stage)));
                    __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt = 0U;
                    if ((4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__stage))) {
                        __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__state = 4U;
                    }
                }
                __Vdlyvval__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v2 
                    = (((QData)((IData)((0xffffffU 
                                         & vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__yi))) 
                        << 0x18U) | (QData)((IData)(
                                                    (0xffffffU 
                                                     & vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__yr))));
                __Vdlyvset__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v2 = 1U;
                __Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v2 
                    = vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ib;
            }
        } else {
            vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__p_rr 
                = (0x3ffffffffffULL & VL_MULS_QQQ(42, 
                                                  (0x3ffffffffffULL 
                                                   & VL_EXTENDS_QI(42,24, vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__br)), 
                                                  (0x3ffffffffffULL 
                                                   & VL_EXTENDS_QI(42,18, vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__wr))));
            vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__p_ii 
                = (0x3ffffffffffULL & VL_MULS_QQQ(42, 
                                                  (0x3ffffffffffULL 
                                                   & VL_EXTENDS_QI(42,24, vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__bi)), 
                                                  (0x3ffffffffffULL 
                                                   & VL_EXTENDS_QI(42,18, vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__wi))));
            vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__p_ri 
                = (0x3ffffffffffULL & VL_MULS_QQQ(42, 
                                                  (0x3ffffffffffULL 
                                                   & VL_EXTENDS_QI(42,24, vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__br)), 
                                                  (0x3ffffffffffULL 
                                                   & VL_EXTENDS_QI(42,18, vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__wi))));
            vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__p_ir 
                = (0x3ffffffffffULL & VL_MULS_QQQ(42, 
                                                  (0x3ffffffffffULL 
                                                   & VL_EXTENDS_QI(42,24, vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__bi)), 
                                                  (0x3ffffffffffULL 
                                                   & VL_EXTENDS_QI(42,18, vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__wr))));
            __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__state = 3U;
        }
    } else if ((1U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__state))) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ai 
            = (0xffffffU & (IData)((vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem
                                    [vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ia] 
                                    >> 0x18U)));
        if (vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__scaling) {
            vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__wr = 0xb505U;
            vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__wi = 0U;
        } else {
            vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__wr 
                = vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cos_k;
            vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__wi 
                = (0x3ffffU & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__inv)
                                ? vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__sin_k
                                : (- vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__sin_k)));
        }
        __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__state = 2U;
        vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ar 
            = (0xffffffU & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem
                                   [vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ia]));
        vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__bi 
            = (0xffffffU & (IData)((vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem
                                    [vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ib] 
                                    >> 0x18U)));
        vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__br 
            = (0xffffffU & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem
                                   [vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ib]));
    } else if (((0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))
                 ? (2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state))
                 : (2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state)))) {
        if (vlSelf->tb_matrix__DOT__dut__DOT__f_ssof) {
            vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__inv 
                = (0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate));
        }
        __Vdlyvval__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v3 
            = vlSelf->tb_matrix__DOT__dut__DOT__grid_a;
        __Vdlyvset__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v3 = 1U;
        __Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v3 
            = ([&]() {
                __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__bitrev__35__x 
                    = vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__widx;
                vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT____Vlvbound_h2bcd5178__0 
                    = (1U & ((IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__bitrev__35__x) 
                             >> 4U));
                __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__bitrev__35__Vfuncout 
                    = ((0x1eU & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__bitrev__35__Vfuncout)) 
                       | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT____Vlvbound_h2bcd5178__0));
                vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT____Vlvbound_h2bcd5178__0 
                    = (1U & ((IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__bitrev__35__x) 
                             >> 3U));
                __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__bitrev__35__Vfuncout 
                    = ((0x1dU & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__bitrev__35__Vfuncout)) 
                       | ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT____Vlvbound_h2bcd5178__0) 
                          << 1U));
                vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT____Vlvbound_h2bcd5178__0 
                    = (1U & ((IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__bitrev__35__x) 
                             >> 2U));
                __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__bitrev__35__Vfuncout 
                    = ((0x1bU & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__bitrev__35__Vfuncout)) 
                       | ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT____Vlvbound_h2bcd5178__0) 
                          << 2U));
                vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT____Vlvbound_h2bcd5178__0 
                    = (1U & ((IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__bitrev__35__x) 
                             >> 1U));
                __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__bitrev__35__Vfuncout 
                    = ((0x17U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__bitrev__35__Vfuncout)) 
                       | ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT____Vlvbound_h2bcd5178__0) 
                          << 3U));
                vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT____Vlvbound_h2bcd5178__0 
                    = (1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__bitrev__35__x));
                __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__bitrev__35__Vfuncout 
                    = ((0xfU & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__bitrev__35__Vfuncout)) 
                       | ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT____Vlvbound_h2bcd5178__0) 
                          << 4U));
                vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__bitrev__Vstatic__i = 5U;
            }(), (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__bitrev__35__Vfuncout));
        __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt 
            = (0x1fU & ((IData)(1U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__widx)));
        if ((0x1fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__widx))) {
            __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__stage = 0U;
            __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__state = 1U;
            __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt = 0U;
            __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__scaling = 1U;
        }
    }
    vlSelf->tb_matrix__DOT__dut__DOT__grid_a = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__grid_ram__a_we)
                                                 ? vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__grid_ram__a_wdata
                                                 : 
                                                vlSelf->tb_matrix__DOT__dut__DOT__grid_ram__DOT__mem
                                                [vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__grid_ram__a_addr]);
    if (((IData)(vlSelf->tb_matrix__DOT__rst) | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__go_tx))) {
        vlSelf->tb_matrix__DOT__flags = 0U;
        vlSelf->tb_matrix__DOT__sync_offset = 0U;
        vlSelf->tb_matrix__DOT__tap_count = 0U;
    } else {
        if (vlSelf->tb_matrix__DOT__dut__DOT__go_rx) {
            vlSelf->tb_matrix__DOT__flags = (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__rx_csi_bad) 
                                              << 1U) 
                                             | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rx_sync_bad));
            vlSelf->tb_matrix__DOT__sync_offset = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__rx_sync_bad)
                                                    ? 0xffffU
                                                    : (IData)(vlSelf->tb_matrix__DOT____Vcellinp__dut__rx_timing));
            vlSelf->tb_matrix__DOT__tap_count = ((1U 
                                                  == 
                                                  (3U 
                                                   & vlSelf->tb_matrix__DOT__mode))
                                                  ? 
                                                 (0xffU 
                                                  & (IData)(vlSelf->tb_matrix__DOT____Vcellinp__dut__csi_count))
                                                  : 0U);
        }
        if (((6U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate)) 
             & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__fs_done))) {
            vlSelf->tb_matrix__DOT__flags = ((0xfffffffeU 
                                              & vlSelf->tb_matrix__DOT__flags) 
                                             | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__fs_fail));
            vlSelf->tb_matrix__DOT__sync_offset = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__fs_fail)
                                                    ? 0xffffU
                                                    : (IData)(vlSelf->tb_matrix__DOT__dut__DOT__fs_offset));
        }
        if (((7U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate)) 
             & (7U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state)))) {
            vlSelf->tb_matrix__DOT__flags = ((0xfffffffdU 
                                              & vlSelf->tb_matrix__DOT__flags) 
                                             | ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__est_fail) 
                                                << 1U));
            vlSelf->tb_matrix__DOT__tap_count = vlSelf->tb_matrix__DOT__dut__DOT__est_count;
            vlSelf->tb_matrix__DOT__flags = ((0xfffffff7U 
                                              & vlSelf->tb_matrix__DOT__flags) 
                                             | ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__est_trunc) 
                                                << 3U));
        }
        if (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__solving) 
             & (0xdU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state)))) {
            vlSelf->tb_matrix__DOT__flags = ((0xfffffffbU 
                                              & vlSelf->tb_matrix__DOT__flags) 
                                             | ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__cg_fail) 
                                                << 2U));
        }
    }
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__cf 
        = (0xfffU & vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__rc);
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__19__i 
        = (0x1fU & (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__rc 
                    >> 0xcU));
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__19__Vfuncout 
        = ((0x10U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__19__i))
            ? 0U : ((8U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__19__i))
                     ? ((4U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__19__i))
                         ? ((2U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__19__i))
                             ? ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__19__i))
                                 ? 0x1918U : 0x31f1U)
                             : ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__19__i))
                                 ? 0x4a50U : 0x61f8U))
                         : ((2U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__19__i))
                             ? ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__19__i))
                                 ? 0x78adU : 0x8e3aU)
                             : ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__19__i))
                                 ? 0xa268U : 0xb505U)))
                     : ((4U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__19__i))
                         ? ((2U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__19__i))
                             ? ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__19__i))
                                 ? 0xc5e4U : 0xd4dbU)
                             : ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__19__i))
                                 ? 0xe1c6U : 0xec83U))
                         : ((2U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__19__i))
                             ? ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__19__i))
                                 ? 0xf4faU : 0xfb15U)
                             : ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__19__i))
                                 ? 0xfec4U : 0x10000U)))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__c0 
        = __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__19__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__20__i 
        = (0x1fU & ((IData)(1U) + (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__rc 
                                   >> 0xcU)));
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__20__Vfuncout 
        = ((0x10U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__20__i))
            ? 0U : ((8U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__20__i))
                     ? ((4U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__20__i))
                         ? ((2U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__20__i))
                             ? ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__20__i))
                                 ? 0x1918U : 0x31f1U)
                             : ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__20__i))
                                 ? 0x4a50U : 0x61f8U))
                         : ((2U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__20__i))
                             ? ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__20__i))
                                 ? 0x78adU : 0x8e3aU)
                             : ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__20__i))
                                 ? 0xa268U : 0xb505U)))
                     : ((4U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__20__i))
                         ? ((2U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__20__i))
                             ? ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__20__i))
                                 ? 0xc5e4U : 0xd4dbU)
                             : ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__20__i))
                                 ? 0xe1c6U : 0xec83U))
                         : ((2U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__20__i))
                             ? ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__20__i))
                                 ? 0xf4faU : 0xfb15U)
                             : ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__20__i))
                                 ? 0xfec4U : 0x10000U)))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__c1 
        = __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__20__Vfuncout;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__sf 
        = (0xfffU & vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__rs);
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__21__i 
        = (0x1fU & (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__rs 
                    >> 0xcU));
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__21__Vfuncout 
        = ((0x10U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__21__i))
            ? 0U : ((8U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__21__i))
                     ? ((4U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__21__i))
                         ? ((2U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__21__i))
                             ? ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__21__i))
                                 ? 0x1918U : 0x31f1U)
                             : ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__21__i))
                                 ? 0x4a50U : 0x61f8U))
                         : ((2U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__21__i))
                             ? ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__21__i))
                                 ? 0x78adU : 0x8e3aU)
                             : ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__21__i))
                                 ? 0xa268U : 0xb505U)))
                     : ((4U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__21__i))
                         ? ((2U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__21__i))
                             ? ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__21__i))
                                 ? 0xc5e4U : 0xd4dbU)
                             : ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__21__i))
                                 ? 0xe1c6U : 0xec83U))
                         : ((2U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__21__i))
                             ? ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__21__i))
                                 ? 0xf4faU : 0xfb15U)
                             : ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__21__i))
                                 ? 0xfec4U : 0x10000U)))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__s0 
        = __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__21__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__22__i 
        = (0x1fU & ((IData)(1U) + (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__rs 
                                   >> 0xcU)));
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__22__Vfuncout 
        = ((0x10U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__22__i))
            ? 0U : ((8U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__22__i))
                     ? ((4U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__22__i))
                         ? ((2U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__22__i))
                             ? ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__22__i))
                                 ? 0x1918U : 0x31f1U)
                             : ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__22__i))
                                 ? 0x4a50U : 0x61f8U))
                         : ((2U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__22__i))
                             ? ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__22__i))
                                 ? 0x78adU : 0x8e3aU)
                             : ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__22__i))
                                 ? 0xa268U : 0xb505U)))
                     : ((4U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__22__i))
                         ? ((2U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__22__i))
                             ? ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__22__i))
                                 ? 0xc5e4U : 0xd4dbU)
                             : ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__22__i))
                                 ? 0xe1c6U : 0xec83U))
                         : ((2U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__22__i))
                             ? ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__22__i))
                                 ? 0xf4faU : 0xfb15U)
                             : ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__22__i))
                                 ? 0xfec4U : 0x10000U)))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__s1 
        = __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__tab__22__Vfuncout;
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__cv 
        = (0x1ffffU & (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__cb 
                       - (0x1ffffU & (((IData)(0x800U) 
                                       + vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__cp) 
                                      >> 0xcU))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__cf 
        = (0xfffU & vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__rc);
    __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__7__i 
        = (0x1fU & (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__rc 
                    >> 0xcU));
    __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__7__Vfuncout 
        = ((0x10U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__7__i))
            ? 0U : ((8U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__7__i))
                     ? ((4U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__7__i))
                         ? ((2U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__7__i))
                             ? ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__7__i))
                                 ? 0x1918U : 0x31f1U)
                             : ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__7__i))
                                 ? 0x4a50U : 0x61f8U))
                         : ((2U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__7__i))
                             ? ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__7__i))
                                 ? 0x78adU : 0x8e3aU)
                             : ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__7__i))
                                 ? 0xa268U : 0xb505U)))
                     : ((4U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__7__i))
                         ? ((2U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__7__i))
                             ? ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__7__i))
                                 ? 0xc5e4U : 0xd4dbU)
                             : ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__7__i))
                                 ? 0xe1c6U : 0xec83U))
                         : ((2U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__7__i))
                             ? ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__7__i))
                                 ? 0xf4faU : 0xfb15U)
                             : ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__7__i))
                                 ? 0xfec4U : 0x10000U)))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__c0 
        = __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__7__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__8__i 
        = (0x1fU & ((IData)(1U) + (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__rc 
                                   >> 0xcU)));
    __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__8__Vfuncout 
        = ((0x10U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__8__i))
            ? 0U : ((8U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__8__i))
                     ? ((4U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__8__i))
                         ? ((2U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__8__i))
                             ? ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__8__i))
                                 ? 0x1918U : 0x31f1U)
                             : ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__8__i))
                                 ? 0x4a50U : 0x61f8U))
                         : ((2U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__8__i))
                             ? ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__8__i))
                                 ? 0x78adU : 0x8e3aU)
                             : ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__8__i))
                                 ? 0xa268U : 0xb505U)))
                     : ((4U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__8__i))
                         ? ((2U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__8__i))
                             ? ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__8__i))
                                 ? 0xc5e4U : 0xd4dbU)
                             : ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__8__i))
                                 ? 0xe1c6U : 0xec83U))
                         : ((2U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__8__i))
                             ? ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__8__i))
                                 ? 0xf4faU : 0xfb15U)
                             : ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__8__i))
                                 ? 0xfec4U : 0x10000U)))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__c1 
        = __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__8__Vfuncout;
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__sv 
        = (0x1ffffU & (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__sb 
                       - (0x1ffffU & (((IData)(0x800U) 
                                       + vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__sp) 
                                      >> 0xcU))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__sf 
        = (0xfffU & vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__rs);
    __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__9__i 
        = (0x1fU & (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__rs 
                    >> 0xcU));
    __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__9__Vfuncout 
        = ((0x10U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__9__i))
            ? 0U : ((8U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__9__i))
                     ? ((4U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__9__i))
                         ? ((2U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__9__i))
                             ? ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__9__i))
                                 ? 0x1918U : 0x31f1U)
                             : ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__9__i))
                                 ? 0x4a50U : 0x61f8U))
                         : ((2U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__9__i))
                             ? ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__9__i))
                                 ? 0x78adU : 0x8e3aU)
                             : ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__9__i))
                                 ? 0xa268U : 0xb505U)))
                     : ((4U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__9__i))
                         ? ((2U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__9__i))
                             ? ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__9__i))
                                 ? 0xc5e4U : 0xd4dbU)
                             : ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__9__i))
                                 ? 0xe1c6U : 0xec83U))
                         : ((2U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__9__i))
                             ? ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__9__i))
                                 ? 0xf4faU : 0xfb15U)
                             : ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__9__i))
                                 ? 0xfec4U : 0x10000U)))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__s0 
        = __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__9__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__10__i 
        = (0x1fU & ((IData)(1U) + (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__rs 
                                   >> 0xcU)));
    __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__10__Vfuncout 
        = ((0x10U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__10__i))
            ? 0U : ((8U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__10__i))
                     ? ((4U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__10__i))
                         ? ((2U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__10__i))
                             ? ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__10__i))
                                 ? 0x1918U : 0x31f1U)
                             : ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__10__i))
                                 ? 0x4a50U : 0x61f8U))
                         : ((2U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__10__i))
                             ? ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__10__i))
                                 ? 0x78adU : 0x8e3aU)
                             : ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__10__i))
                                 ? 0xa268U : 0xb505U)))
                     : ((4U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__10__i))
                         ? ((2U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__10__i))
                             ? ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__10__i))
                                 ? 0xc5e4U : 0xd4dbU)
                             : ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__10__i))
                                 ? 0xe1c6U : 0xec83U))
                         : ((2U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__10__i))
                             ? ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__10__i))
                                 ? 0xf4faU : 0xfb15U)
                             : ((1U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__10__i))
                                 ? 0xfec4U : 0x10000U)))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__s1 
        = __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__tab__10__Vfuncout;
    vlSelf->tb_matrix__DOT__dut__DOT__fill_done = (
                                                   (1U 
                                                    == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tstate)) 
                                                   & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__map_valid) 
                                                      & (0xfffU 
                                                         == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__map_index))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__z4 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__z3;
    vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__ref_bit_ram__a_we 
        = ((~ (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__done)) 
           & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__busy));
    __Vfunc_tb_matrix__DOT__dut__DOT__u_prbs__DOT__step__0__x 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__s;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_prbs__DOT__step__0__Vfuncout 
        = (VL_SHIFTR_III(32,32,32, __Vfunc_tb_matrix__DOT__dut__DOT__u_prbs__DOT__step__0__x, 1U) 
           ^ ((1U & __Vfunc_tb_matrix__DOT__dut__DOT__u_prbs__DOT__step__0__x)
               ? 0x80200003U : 0U));
    vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__s1 
        = __Vfunc_tb_matrix__DOT__dut__DOT__u_prbs__DOT__step__0__Vfuncout;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__p2 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__p_q;
    vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__diff 
        = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__ref_rdata) 
           ^ (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__got));
    vlSelf->tb_matrix__DOT__dut__DOT__grid_b = vlSelf->tb_matrix__DOT__dut__DOT__grid_ram__DOT__mem
        [((5U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))
           ? ((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))
               ? (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__xa7)
               : (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__i))
           : ((0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))
               ? (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__idx)
               : ((0xfe0U & (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__j) 
                              - (IData)(0x10U)) << 5U)) 
                  | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__n))))];
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__ph 
        = (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__inc 
           * ((0xf00U & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__cnt) 
                         << 8U)) | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__d)));
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__cn 
        = ((2U & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__cn) 
                  << 1U)) | (1U & VL_REDXOR_32((0xc0000000U 
                                                & vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__ph))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__c6 
        = (0x3ffffU & ((2U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__cn))
                        ? (- vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__cv)
                        : vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__cv));
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__sn 
        = ((2U & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__sn) 
                  << 1U)) | (1U & (((vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__ph 
                                     - (IData)(0x40000000U)) 
                                    >> 0x1fU) ^ ((vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__ph 
                                                  - (IData)(0x40000000U)) 
                                                 >> 0x1eU))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__s6 
        = (0x3ffffU & ((2U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__sn))
                        ? (- vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__sv)
                        : vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__sv));
    if (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__pass_done) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__acc 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__dot;
    }
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_sat 
        = ((~ (IData)(vlSelf->tb_matrix__DOT__rst)) 
           & (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__mac_valid) 
               & ((vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__yi 
                   | vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__yq) 
                  >> 0x18U)) | (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__v) 
                                 >> 6U) & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__wsat8))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_train__DOT__t 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_train__DOT__t;
    vlSelf->tb_matrix__DOT__dut__DOT__tr_valid = __Vdly__tb_matrix__DOT__dut__DOT__tr_valid;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__state 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cp__DOT__state;
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__scaling 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__scaling;
    if (__Vdlyvset__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v0) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[__Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v0] 
            = __Vdlyvval__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v0;
    }
    if (__Vdlyvset__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v1) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[__Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v1] 
            = __Vdlyvval__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v1;
    }
    if (__Vdlyvset__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v2) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[__Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v2] 
            = __Vdlyvval__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v2;
    }
    if (__Vdlyvset__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v3) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[__Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v3] 
            = __Vdlyvval__tb_matrix__DOT__dut__DOT__u_fft__DOT__mem__v3;
    }
    vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state;
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__state 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__state;
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt;
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__stage 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_fft__DOT__stage;
    if (vlSelf->tb_matrix__DOT__rst) {
        __Vdly__tb_matrix__DOT__dut__DOT__rstate = 0U;
    } else if ((4U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))) {
        if ((2U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))) {
            if ((1U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))) {
                if ((7U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state))) {
                    __Vdly__tb_matrix__DOT__dut__DOT__rstate 
                        = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__est_fail)
                            ? 4U : 1U);
                }
            } else if (vlSelf->tb_matrix__DOT__dut__DOT__fs_done) {
                __Vdly__tb_matrix__DOT__dut__DOT__rstate 
                    = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__fs_fail)
                        ? 4U : ((2U == (3U & vlSelf->tb_matrix__DOT__mode))
                                 ? 7U : 1U));
            }
        } else if ((1U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))) {
            if ((0xdU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))) {
                __Vdly__tb_matrix__DOT__dut__DOT__rstate 
                    = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__cg_fail)
                        ? 4U : 2U);
            }
        } else {
            __Vdly__tb_matrix__DOT__dut__DOT__rstate = 0U;
        }
    } else if ((2U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))) {
        if ((1U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))) {
            if ((3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__state))) {
                __Vdly__tb_matrix__DOT__dut__DOT__rstate = 4U;
            }
        } else if ((4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state))) {
            __Vdly__tb_matrix__DOT__dut__DOT__rstate = 3U;
        }
    } else if ((1U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))) {
        if ((3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__state))) {
            __Vdly__tb_matrix__DOT__dut__DOT__rstate 
                = ((0U != (3U & vlSelf->tb_matrix__DOT__mode))
                    ? 5U : 2U);
        }
    } else if (vlSelf->tb_matrix__DOT__dut__DOT__go_rx) {
        __Vdly__tb_matrix__DOT__dut__DOT__rstate = 
            ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__rx_bad)
              ? 4U : ((0xffffU == (IData)(vlSelf->tb_matrix__DOT____Vcellinp__dut__rx_timing))
                       ? 6U : ((2U == (3U & vlSelf->tb_matrix__DOT__mode))
                                ? 7U : 1U)));
    }
    vlSelf->tb_matrix__DOT__dut__DOT__cg_fail = __Vdly__tb_matrix__DOT__dut__DOT__cg_fail;
    vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__state 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_demap__DOT__state;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__state 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cpr__DOT__state;
    vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state;
    vlSelf->tb_matrix__DOT__dut__DOT__prbs_data = (
                                                   (2U 
                                                    & (vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__s1 
                                                       << 1U)) 
                                                   | (1U 
                                                      & vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__s));
    vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__wrong 
        = (3U & ((1U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__diff)) 
                 + VL_SHIFTR_III(2,2,32, (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__diff), 1U)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__idx 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_demap__DOT__idx;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__n 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cp__DOT__n;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__j 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cp__DOT__j;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__cn 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__cn;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__cv 
        = (0x1ffffU & (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__cb 
                       - (0x1ffffU & (((IData)(0x800U) 
                                       + vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__cp) 
                                      >> 0xcU))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__sn 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__sn;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__sv 
        = (0x1ffffU & (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__sb 
                       - (0x1ffffU & (((IData)(0x800U) 
                                       + vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__sp) 
                                      >> 0xcU))));
    if (vlSelf->tb_matrix__DOT__rst) {
        __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__state = 0U;
    } else if ((0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__state))) {
        if (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__go) 
             & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__is_div))) {
            if (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__bad) {
                vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__div_err = 1U;
                __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__state = 2U;
            } else {
                vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__div_err = 0U;
                __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__state = 1U;
            }
            __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__quot = 0U;
            __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__cnt = 0U;
            vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__rem 
                = VL_SHIFTRS_QQI(64,64,32, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_div__num, 0x10U);
            __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__low 
                = (0xffffU & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_div__num));
            __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__d 
                = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_div__den;
        }
    } else if ((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__state))) {
        __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__low 
            = (0xffffU & VL_SHIFTL_III(16,16,32, (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__low), 1U));
        __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__quot 
            = ((vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__quot 
                << 1U) | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__fits));
        __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__cnt 
            = (0x1fU & ((IData)(1U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__cnt)));
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__rem 
            = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__fits)
                ? (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__next 
                   - vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__d)
                : vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__next);
        if ((0x1fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__cnt))) {
            __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__state = 2U;
        }
    } else {
        __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__state = 0U;
    }
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__state 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__state;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__cnt 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__cnt;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__quot 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__quot;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__d 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__d;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__low 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__low;
    vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__tx_ram__a_we 
        = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__q_valid) 
           | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tr_valid));
    vlSelf->tb_matrix__DOT__dut__DOT__u_train__DOT__busy 
        = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__tr_done) 
           | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tr_valid));
    vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__tx_ram__a_wdata 
        = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__tr_valid)
            ? (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__tr_valid) 
                & (0U == (0xffU & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_train__DOT__t))))
                ? 0x2000U : 0U) : vlSelf->tb_matrix__DOT__dut__DOT__q_data);
    if (vlSelf->tb_matrix__DOT__dut__DOT__go_tx) {
        vlSelf->tb_matrix__DOT__dut__DOT__tx_tr = (1U 
                                                   & vlSelf->tb_matrix__DOT__train);
    }
    vlSelf->tb_matrix__DOT__dut__DOT____VdfgTmp_h3de7db6f__0 
        = ((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tstate)) 
           & (4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__last_word 
        = (0x1fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt));
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__last_bfly 
        = (0xfU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt));
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__29__v 
        = (0xffffffffffffULL & (VL_EXTENDS_QQ(48,42, vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__p_rr) 
                                - VL_EXTENDS_QQ(48,42, vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__p_ii)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q 
        = (0xffffffffffffULL & VL_SHIFTRS_QQI(48,48,32, __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__29__v, 0x10U));
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__half 
        = (1U & (IData)((__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__29__v 
                         >> 0xfU)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__rest 
        = (0U != (0x7fffULL & __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__29__v));
    if (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__half) 
         & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__rest) 
            | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)))) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q 
            = (0xffffffffffffULL & (1ULL + vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q));
    }
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__29__Vfuncout 
        = (VL_LTS_IQQ(48, 0x7fffffULL, vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)
            ? 0x17fffffU : (VL_GTS_IQQ(48, 0xffffff800000ULL, vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)
                             ? 0x1800000U : (0xffffffU 
                                             & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__tr 
        = __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__29__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__30__v 
        = (0xffffffffffffULL & (VL_EXTENDS_QQ(48,42, vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__p_ri) 
                                + VL_EXTENDS_QQ(48,42, vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__p_ir)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q 
        = (0xffffffffffffULL & VL_SHIFTRS_QQI(48,48,32, __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__30__v, 0x10U));
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__half 
        = (1U & (IData)((__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__30__v 
                         >> 0xfU)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__rest 
        = (0U != (0x7fffULL & __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__30__v));
    if (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__half) 
         & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__rest) 
            | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)))) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q 
            = (0xffffffffffffULL & (1ULL + vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q));
    }
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__30__Vfuncout 
        = (VL_LTS_IQQ(48, 0x7fffffULL, vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)
            ? 0x17fffffU : (VL_GTS_IQQ(48, 0xffffff800000ULL, vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)
                             ? 0x1800000U : (0xffffffU 
                                             & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ti 
        = __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__30__Vfuncout;
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__pos 
        = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt) 
           & (((IData)(1U) << (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__stage)) 
              - (IData)(1U)));
    vlSelf->tb_matrix__DOT__dut__DOT__fs_done = 0U;
    if (vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__v2) {
        __Vdly__tb_matrix__DOT__dut__DOT__u_sync__DOT__acc 
            = (0x1ffffffffffULL & ((vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__acc 
                                    + (QData)((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__ii))) 
                                   + (QData)((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__qq))));
    }
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__z3 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__z2;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__p_q 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__p_ram__DOT__mem
        [((4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))
           ? (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__xa7)
           : (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__i))];
    vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__last_j 
        = (0x8fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__j));
    __Vfunc_tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__36__x 
        = (0xffffffU & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__grid_b));
    vlSelf->tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__Vstatic__r 
        = (0x1fffffU & VL_EXTENDS_II(21,20, (0xfffffU 
                                             & (__Vfunc_tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__36__x 
                                                >> 4U))));
    if ((IData)(((__Vfunc_tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__36__x 
                  >> 3U) & (0U != (0x17U & __Vfunc_tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__36__x))))) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__Vstatic__r 
            = (0x1fffffU & ((IData)(1U) + vlSelf->tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__Vstatic__r));
    }
    __Vfunc_tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__36__Vfuncout 
        = (VL_LTS_III(21, 0x7fffU, vlSelf->tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__Vstatic__r)
            ? 0x17fffU : (VL_GTS_III(21, 0x1f8000U, vlSelf->tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__Vstatic__r)
                           ? 0x18000U : (0xffffU & vlSelf->tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__Vstatic__r)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_quant__DOT__i 
        = __Vfunc_tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__36__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__37__x 
        = (0xffffffU & (IData)((vlSelf->tb_matrix__DOT__dut__DOT__grid_b 
                                >> 0x18U)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__Vstatic__r 
        = (0x1fffffU & VL_EXTENDS_II(21,20, (0xfffffU 
                                             & (__Vfunc_tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__37__x 
                                                >> 4U))));
    if ((IData)(((__Vfunc_tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__37__x 
                  >> 3U) & (0U != (0x17U & __Vfunc_tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__37__x))))) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__Vstatic__r 
            = (0x1fffffU & ((IData)(1U) + vlSelf->tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__Vstatic__r));
    }
    __Vfunc_tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__37__Vfuncout 
        = (VL_LTS_III(21, 0x7fffU, vlSelf->tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__Vstatic__r)
            ? 0x17fffU : (VL_GTS_III(21, 0x1f8000U, vlSelf->tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__Vstatic__r)
                           ? 0x18000U : (0xffffU & vlSelf->tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__Vstatic__r)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_quant__DOT__q 
        = __Vfunc_tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__37__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__fold__5__ph 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__ph;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__fold__5__Vfuncout 
        = (0x1ffffU & ((0x40000000U & __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__fold__5__ph)
                        ? ((IData)(0x10000U) - (0xffffU 
                                                & (__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__fold__5__ph 
                                                   >> 0xeU)))
                        : (0xffffU & (__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__fold__5__ph 
                                      >> 0xeU))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__rc 
        = __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__fold__5__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__fold__6__ph 
        = (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__ph 
           - (IData)(0x40000000U));
    __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__fold__6__Vfuncout 
        = (0x1ffffU & ((0x40000000U & __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__fold__6__ph)
                        ? ((IData)(0x10000U) - (0xffffU 
                                                & (__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__fold__6__ph 
                                                   >> 0xeU)))
                        : (0xffffU & (__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__fold__6__ph 
                                      >> 0xeU))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__rs 
        = __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__fold__6__Vfuncout;
    if (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_valid) {
        __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__cnt = 0U;
    } else if (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__issue) {
        __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__cnt 
            = (0x3ffU & ((IData)(1U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__cnt)));
    }
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__ph 
        = (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__inc2 
           * (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__t2));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__next 
        = ((vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__rem 
            << 1U) | (QData)((IData)((1U & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__low) 
                                            >> 0xfU)))));
    if (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__v) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__dot 
            = (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__first)
                 ? 0ULL : vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__dot) 
               + VL_EXTENDS_QQ(64,49, (0x1ffffffffffffULL 
                                       & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__cj)
                                           ? (VL_EXTENDS_QQ(49,48, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__p_rr) 
                                              + VL_EXTENDS_QQ(49,48, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__p_ii))
                                           : (VL_EXTENDS_QQ(49,48, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__p_rr) 
                                              - VL_EXTENDS_QQ(49,48, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__p_ii))))));
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__m_im 
            = (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__first)
                 ? 0ULL : vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__m_im) 
               + VL_EXTENDS_QQ(64,49, (0x1ffffffffffffULL 
                                       & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__cj)
                                           ? (VL_EXTENDS_QQ(49,48, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__p_ri) 
                                              - VL_EXTENDS_QQ(49,48, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__p_ir))
                                           : (VL_EXTENDS_QQ(49,48, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__p_ri) 
                                              + VL_EXTENDS_QQ(49,48, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__p_ir))))));
    }
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__pass_done 
        = (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__v) 
            & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__last)) 
           & (~ (IData)(vlSelf->tb_matrix__DOT__rst)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__wsat8 
        = (1U & ((vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__wi 
                  | vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__wq) 
                 >> 0x18U));
    if (__Vdlyvset__tb_matrix__DOT__dut__DOT__grid_ram__DOT__mem__v0) {
        vlSelf->tb_matrix__DOT__dut__DOT__grid_ram__DOT__mem[__Vdlyvdim0__tb_matrix__DOT__dut__DOT__grid_ram__DOT__mem__v0] 
            = __Vdlyvval__tb_matrix__DOT__dut__DOT__grid_ram__DOT__mem__v0;
    }
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__31__sh 
        = (2U > (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__stage));
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__31__v 
        = (0xffffffffffffULL & (VL_EXTENDS_QI(48,24, vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ar) 
                                + VL_EXTENDS_QI(48,24, 
                                                (0xffffffU 
                                                 & vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__tr))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q 
        = (0xffffffffffffULL & VL_SHIFTRS_QQI(48,48,32, __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__31__v, __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__31__sh));
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__half 
        = ((0U != __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__31__sh) 
           & ((0x2fU >= (0x3fU & (__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__31__sh 
                                  - (IData)(1U)))) 
              && (1U & (IData)((__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__31__v 
                                >> (0x3fU & (__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__31__sh 
                                             - (IData)(1U))))))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__rest 
        = (VL_LTS_III(32, 1U, __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__31__sh) 
           & (0U != (__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__31__v 
                     & (VL_SHIFTL_QQI(48,48,32, 1ULL, 
                                      (__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__31__sh 
                                       - (IData)(1U))) 
                        - 1ULL))));
    if (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__half) 
         & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__rest) 
            | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)))) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q 
            = (0xffffffffffffULL & (1ULL + vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q));
    }
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__31__Vfuncout 
        = (VL_LTS_IQQ(48, 0x7fffffULL, vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)
            ? 0x17fffffU : (VL_GTS_IQQ(48, 0xffffff800000ULL, vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)
                             ? 0x1800000U : (0xffffffU 
                                             & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__xr 
        = __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__31__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__33__sh 
        = (2U > (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__stage));
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__33__v 
        = (0xffffffffffffULL & (VL_EXTENDS_QI(48,24, vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ar) 
                                - VL_EXTENDS_QI(48,24, 
                                                (0xffffffU 
                                                 & vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__tr))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q 
        = (0xffffffffffffULL & VL_SHIFTRS_QQI(48,48,32, __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__33__v, __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__33__sh));
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__half 
        = ((0U != __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__33__sh) 
           & ((0x2fU >= (0x3fU & (__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__33__sh 
                                  - (IData)(1U)))) 
              && (1U & (IData)((__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__33__v 
                                >> (0x3fU & (__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__33__sh 
                                             - (IData)(1U))))))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__rest 
        = (VL_LTS_III(32, 1U, __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__33__sh) 
           & (0U != (__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__33__v 
                     & (VL_SHIFTL_QQI(48,48,32, 1ULL, 
                                      (__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__33__sh 
                                       - (IData)(1U))) 
                        - 1ULL))));
    if (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__half) 
         & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__rest) 
            | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)))) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q 
            = (0xffffffffffffULL & (1ULL + vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q));
    }
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__33__Vfuncout 
        = (VL_LTS_IQQ(48, 0x7fffffULL, vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)
            ? 0x17fffffU : (VL_GTS_IQQ(48, 0xffffff800000ULL, vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)
                             ? 0x1800000U : (0xffffffU 
                                             & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__yr 
        = __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__33__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__32__sh 
        = (2U > (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__stage));
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__32__v 
        = (0xffffffffffffULL & (VL_EXTENDS_QI(48,24, vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ai) 
                                + VL_EXTENDS_QI(48,24, 
                                                (0xffffffU 
                                                 & vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ti))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q 
        = (0xffffffffffffULL & VL_SHIFTRS_QQI(48,48,32, __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__32__v, __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__32__sh));
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__half 
        = ((0U != __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__32__sh) 
           & ((0x2fU >= (0x3fU & (__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__32__sh 
                                  - (IData)(1U)))) 
              && (1U & (IData)((__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__32__v 
                                >> (0x3fU & (__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__32__sh 
                                             - (IData)(1U))))))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__rest 
        = (VL_LTS_III(32, 1U, __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__32__sh) 
           & (0U != (__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__32__v 
                     & (VL_SHIFTL_QQI(48,48,32, 1ULL, 
                                      (__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__32__sh 
                                       - (IData)(1U))) 
                        - 1ULL))));
    if (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__half) 
         & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__rest) 
            | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)))) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q 
            = (0xffffffffffffULL & (1ULL + vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q));
    }
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__32__Vfuncout 
        = (VL_LTS_IQQ(48, 0x7fffffULL, vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)
            ? 0x17fffffU : (VL_GTS_IQQ(48, 0xffffff800000ULL, vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)
                             ? 0x1800000U : (0xffffffU 
                                             & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__xi 
        = __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__32__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__34__sh 
        = (2U > (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__stage));
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__34__v 
        = (0xffffffffffffULL & (VL_EXTENDS_QI(48,24, vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ai) 
                                - VL_EXTENDS_QI(48,24, 
                                                (0xffffffU 
                                                 & vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ti))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q 
        = (0xffffffffffffULL & VL_SHIFTRS_QQI(48,48,32, __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__34__v, __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__34__sh));
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__half 
        = ((0U != __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__34__sh) 
           & ((0x2fU >= (0x3fU & (__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__34__sh 
                                  - (IData)(1U)))) 
              && (1U & (IData)((__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__34__v 
                                >> (0x3fU & (__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__34__sh 
                                             - (IData)(1U))))))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__rest 
        = (VL_LTS_III(32, 1U, __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__34__sh) 
           & (0U != (__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__34__v 
                     & (VL_SHIFTL_QQI(48,48,32, 1ULL, 
                                      (__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__34__sh 
                                       - (IData)(1U))) 
                        - 1ULL))));
    if (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__half) 
         & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__rest) 
            | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)))) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q 
            = (0xffffffffffffULL & (1ULL + vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q));
    }
    __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__34__Vfuncout 
        = (VL_LTS_IQQ(48, 0x7fffffULL, vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)
            ? 0x17fffffU : (VL_GTS_IQQ(48, 0xffffff800000ULL, vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q)
                             ? 0x1800000U : (0xffffffU 
                                             & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__yi 
        = __Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__34__Vfuncout;
    if (vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__scaling) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ia 
            = (0x1fU & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt));
        vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ib 
            = (0x1fU & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt));
    } else {
        vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ia 
            = (0x1fU & (VL_SHIFTL_III(5,5,32, ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt) 
                                               - (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__pos)), 1U) 
                        | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__pos)));
        vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ib 
            = (0x1fU & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ia) 
                        | ((IData)(1U) << (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__stage))));
    }
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__k 
        = (0xfU & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__pos) 
                   << (7U & ((IData)(4U) - (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__stage)))));
    if (vlSelf->tb_matrix__DOT__rst) {
        __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__v = 0U;
        vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__run = 0U;
    } else {
        __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__v 
            = ((0x7eU & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__v) 
                         << 1U)) | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__v1));
        if (vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__busy) {
            if (vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__summed) {
                if (vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__noise) {
                    vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__thr 
                        = (0x7ffffffffffULL & (3ULL 
                                               * vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__acc));
                    vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__noise = 0U;
                    __Vdly__tb_matrix__DOT__dut__DOT__u_sync__DOT__d = 0U;
                } else if (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__hit) 
                            | (0x10U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__d)))) {
                    vlSelf->tb_matrix__DOT__dut__DOT__fs_offset 
                        = vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__d;
                    vlSelf->tb_matrix__DOT__dut__DOT__fs_fail 
                        = (1U & (~ (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__hit)));
                    vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__run = 0U;
                    vlSelf->tb_matrix__DOT__dut__DOT__fs_done = 1U;
                } else {
                    __Vdly__tb_matrix__DOT__dut__DOT__u_sync__DOT__d 
                        = (0x1fU & ((IData)(1U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__d)));
                }
                __Vdly__tb_matrix__DOT__dut__DOT__u_sync__DOT__acc = 0ULL;
            }
        } else if (vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__u_sync__start) {
            vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__run = 1U;
            vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__noise = 1U;
            __Vdly__tb_matrix__DOT__dut__DOT__u_sync__DOT__acc = 0ULL;
        }
    }
    vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__acc 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_sync__DOT__acc;
    vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__d 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_sync__DOT__d;
    if (__Vdlyvset__tb_matrix__DOT__dut__DOT__u_cg__DOT__p_ram__DOT__mem__v0) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__p_ram__DOT__mem[__Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_cg__DOT__p_ram__DOT__mem__v0] 
            = __Vdlyvval__tb_matrix__DOT__dut__DOT__u_cg__DOT__p_ram__DOT__mem__v0;
    }
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__i 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__i;
    if (vlSelf->tb_matrix__DOT__rst) {
        __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__state = 0U;
    } else if ((4U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state))) {
        if ((2U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state))) {
            if ((1U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state))) {
                __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__state = 0U;
            } else {
                __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__tap 
                    = (3U & ((IData)(1U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__tap)));
                __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__state 
                    = (((7U & ((IData)(1U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__tap))) 
                        == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__est_count))
                        ? 7U : 3U);
            }
        } else if ((1U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state))) {
            if (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_valid) {
                vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gain 
                    = (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gq) 
                        << 0x10U) | (0xffffU & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gi)));
                __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__state = 6U;
                if (((vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gi 
                      != (((QData)((IData)((0x1fffffffU 
                                            & (- (IData)(
                                                         (1U 
                                                          & (IData)(
                                                                    (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gi 
                                                                     >> 0xfU)))))))) 
                           << 0x10U) | (QData)((IData)(
                                                       (0xffffU 
                                                        & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gi)))))) 
                     | (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gq 
                        != (((QData)((IData)((0x1fffffffU 
                                              & (- (IData)(
                                                           (1U 
                                                            & (IData)(
                                                                      (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gq 
                                                                       >> 0xfU)))))))) 
                             << 0x10U) | (QData)((IData)(
                                                         (0xffffU 
                                                          & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gq)))))))) {
                    vlSelf->tb_matrix__DOT__dut__DOT__est_fail = 1U;
                    __Vdly__tb_matrix__DOT__dut__DOT__est_count = 0U;
                    __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__state = 7U;
                }
            }
        } else if (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__ang_done) {
            vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__inc 
                = (((- (IData)((((IData)(0x80U) + vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__angle) 
                                >> 0x1fU))) << 0x18U) 
                   | (((IData)(0x80U) + vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__angle) 
                      >> 8U));
            __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__state = 5U;
            if (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__weak_c) 
                 | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__back))) {
                vlSelf->tb_matrix__DOT__dut__DOT__est_fail = 1U;
                __Vdly__tb_matrix__DOT__dut__DOT__est_count = 0U;
                __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__state = 7U;
            }
        }
    } else if ((2U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state))) {
        if ((1U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state))) {
            if (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_valid) {
                vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__back 
                    = ((IData)((vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_re 
                                >> 0x3fU)) & (0ULL 
                                              == vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_im));
                __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__state = 4U;
            }
        } else if (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_valid) {
            if (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__hit) 
                 & (4U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__est_count)))) {
                __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v0 
                    = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__scan;
                __Vdlyvset__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v0 = 1U;
                __Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v0 
                    = (3U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__est_count));
                __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_e__v0 
                    = (0xfffffffffULL & vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_re);
                __Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_est__DOT__path_e__v0 
                    = (3U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__est_count));
                __Vdly__tb_matrix__DOT__dut__DOT__est_count 
                    = (7U & ((IData)(1U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__est_count)));
            } else if (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__hit) {
                if (((0xfffffffffULL & vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_re) 
                     > vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_e
                     [vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__weak])) {
                    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__n = 3U;
                    if ((0U >= (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__weak))) {
                        __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v1 
                            = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_d
                            [1U];
                        __Vdlyvset__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v1 = 1U;
                        __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_e__v1 
                            = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_e
                            [1U];
                    }
                    if ((1U >= (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__weak))) {
                        __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v2 
                            = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_d
                            [2U];
                        __Vdlyvset__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v2 = 1U;
                        __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_e__v2 
                            = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_e
                            [2U];
                    }
                    if ((2U >= (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__weak))) {
                        __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v3 
                            = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_d
                            [3U];
                        __Vdlyvset__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v3 = 1U;
                        __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_e__v3 
                            = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_e
                            [3U];
                    }
                    __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v4 
                        = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__scan;
                    __Vdlyvset__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v4 = 1U;
                    __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_e__v4 
                        = (0xfffffffffULL & vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_re);
                }
                vlSelf->tb_matrix__DOT__dut__DOT__est_trunc = 1U;
            }
            __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__scan 
                = (0x1fU & ((IData)(1U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__scan)));
            if ((0x10U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__scan))) {
                __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__state = 3U;
                if (((0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__est_count)) 
                     & (~ (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__hit)))) {
                    vlSelf->tb_matrix__DOT__dut__DOT__est_fail = 1U;
                    __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__state = 7U;
                }
            }
        }
    } else if ((1U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state))) {
        if (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_valid) {
            vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__thr 
                = ((0x1000ULL < (0x7ffffffffffULL & 
                                 (3ULL * (0x1ffffffffffULL 
                                          & vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_re))))
                    ? (0x7ffffffffffULL & (3ULL * (0x1ffffffffffULL 
                                                   & vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_re)))
                    : 0x1000ULL);
            __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__state = 2U;
        }
    } else if (vlSelf->tb_matrix__DOT__dut__DOT__est_start) {
        __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__state = 1U;
        __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__cnt = 0U;
        __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__scan = 0U;
        __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__tap = 0U;
        __Vdly__tb_matrix__DOT__dut__DOT__est_count = 0U;
        vlSelf->tb_matrix__DOT__dut__DOT__est_trunc = 0U;
        vlSelf->tb_matrix__DOT__dut__DOT__est_fail = 0U;
    }
    vlSelf->tb_matrix__DOT__dut__DOT__est_count = __Vdly__tb_matrix__DOT__dut__DOT__est_count;
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__cnt 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__cnt;
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__scan 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__scan;
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__tap 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__tap;
    if (__Vdlyvset__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v0) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_e[__Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_est__DOT__path_e__v0] 
            = __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_e__v0;
        vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_d[__Vdlyvdim0__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v0] 
            = __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v0;
    }
    if (__Vdlyvset__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v1) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_e[0U] 
            = __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_e__v1;
        vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_d[0U] 
            = __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v1;
    }
    if (__Vdlyvset__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v2) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_e[1U] 
            = __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_e__v2;
        vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_d[1U] 
            = __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v2;
    }
    if (__Vdlyvset__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v3) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_e[2U] 
            = __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_e__v3;
        vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_d[2U] 
            = __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v3;
    }
    if (__Vdlyvset__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v4) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_e[3U] 
            = __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_e__v4;
        vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_d[3U] 
            = __Vdlyvval__tb_matrix__DOT__dut__DOT__u_est__DOT__path_d__v4;
    }
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__fits 
        = (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__next 
           >= vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__d);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cos_k 
        = (0x3ffffU & ((8U >= (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__k))
                        ? ([&]() {
                    vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__25__k 
                        = vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__k;
                    vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__25__Vfuncout 
                        = ((8U & (IData)(vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__25__k))
                            ? 0U : ((4U & (IData)(vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__25__k))
                                     ? ((2U & (IData)(vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__25__k))
                                         ? ((1U & (IData)(vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__25__k))
                                             ? 0x31f1U
                                             : 0x61f8U)
                                         : ((1U & (IData)(vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__25__k))
                                             ? 0x8e3aU
                                             : 0xb505U))
                                     : ((2U & (IData)(vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__25__k))
                                         ? ((1U & (IData)(vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__25__k))
                                             ? 0xd4dbU
                                             : 0xec83U)
                                         : ((1U & (IData)(vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__25__k))
                                             ? 0xfb15U
                                             : 0x10000U))));
                }(), vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__25__Vfuncout)
                        : (- ([&]() {
                        vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__26__k 
                            = (0xfU & (- (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__k)));
                        vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__26__Vfuncout 
                            = ((8U & (IData)(vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__26__k))
                                ? 0U : ((4U & (IData)(vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__26__k))
                                         ? ((2U & (IData)(vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__26__k))
                                             ? ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__26__k))
                                                 ? 0x31f1U
                                                 : 0x61f8U)
                                             : ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__26__k))
                                                 ? 0x8e3aU
                                                 : 0xb505U))
                                         : ((2U & (IData)(vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__26__k))
                                             ? ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__26__k))
                                                 ? 0xd4dbU
                                                 : 0xec83U)
                                             : ((1U 
                                                 & (IData)(vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__26__k))
                                                 ? 0xfb15U
                                                 : 0x10000U))));
                    }(), vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__26__Vfuncout))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__sin_k 
        = ((8U >= (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__k))
            ? ([&]() {
                vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__27__k 
                    = (0xfU & ((IData)(8U) - (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__k)));
                vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__27__Vfuncout 
                    = ((8U & (IData)(vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__27__k))
                        ? 0U : ((4U & (IData)(vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__27__k))
                                 ? ((2U & (IData)(vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__27__k))
                                     ? ((1U & (IData)(vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__27__k))
                                         ? 0x31f1U : 0x61f8U)
                                     : ((1U & (IData)(vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__27__k))
                                         ? 0x8e3aU : 0xb505U))
                                 : ((2U & (IData)(vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__27__k))
                                     ? ((1U & (IData)(vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__27__k))
                                         ? 0xd4dbU : 0xec83U)
                                     : ((1U & (IData)(vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__27__k))
                                         ? 0xfb15U : 0x10000U))));
            }(), vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__27__Vfuncout)
            : ([&]() {
                vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__28__k 
                    = (0xfU & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__k) 
                               - (IData)(8U)));
                vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__28__Vfuncout 
                    = ((8U & (IData)(vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__28__k))
                        ? 0U : ((4U & (IData)(vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__28__k))
                                 ? ((2U & (IData)(vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__28__k))
                                     ? ((1U & (IData)(vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__28__k))
                                         ? 0x31f1U : 0x61f8U)
                                     : ((1U & (IData)(vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__28__k))
                                         ? 0x8e3aU : 0xb505U))
                                 : ((2U & (IData)(vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__28__k))
                                     ? ((1U & (IData)(vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__28__k))
                                         ? 0xd4dbU : 0xec83U)
                                     : ((1U & (IData)(vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__28__k))
                                         ? 0xfb15U : 0x10000U))));
            }(), vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__28__Vfuncout));
    vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__hit 
        = (((vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__acc 
             << 4U) > vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__thr) 
           & (0x100ULL < vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__acc));
    vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__busy 
        = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__fs_done) 
           | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__run));
    vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__ii 
        = (0x7fffffffU & VL_MULS_III(31, (0x7fffffffU 
                                          & VL_EXTENDS_II(31,16, 
                                                          (0xffffU 
                                                           & vlSelf->tb_matrix__DOT__dut__DOT__rx_rdata))), 
                                     (0x7fffffffU & 
                                      VL_EXTENDS_II(31,16, 
                                                    (0xffffU 
                                                     & vlSelf->tb_matrix__DOT__dut__DOT__rx_rdata)))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__qq 
        = (0x7fffffffU & VL_MULS_III(31, (0x7fffffffU 
                                          & VL_EXTENDS_II(31,16, 
                                                          (vlSelf->tb_matrix__DOT__dut__DOT__rx_rdata 
                                                           >> 0x10U))), 
                                     (0x7fffffffU & 
                                      VL_EXTENDS_II(31,16, 
                                                    (vlSelf->tb_matrix__DOT__dut__DOT__rx_rdata 
                                                     >> 0x10U)))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__v2 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__v1;
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__z2 
        = vlSelf->tb_matrix__DOT__dut__DOT__rx_rdata;
    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__xa 
        = ((0xffffffffffff000ULL & (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__xa 
                                    << 0xcU)) | (QData)((IData)(
                                                                (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__xm) 
                                                                  << 5U) 
                                                                 | (0x1fU 
                                                                    & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__c1) 
                                                                       >> 7U))))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__xa7 
        = (0xfffU & (IData)((vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__xa 
                             >> 0x30U)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__lo_a 
        = ((vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_e
            [1U] <= vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_e
            [0U]) ? 1U : 0U);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__lo_b 
        = ((vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_e
            [3U] <= vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_e
            [2U]) ? 3U : 2U);
    vlSelf->tb_matrix__DOT__dut__DOT__est_start = (
                                                   (2U 
                                                    == 
                                                    (3U 
                                                     & vlSelf->tb_matrix__DOT__mode)) 
                                                   & ((((IData)(vlSelf->tb_matrix__DOT__dut__DOT__go_rx) 
                                                        & (~ (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rx_bad))) 
                                                       & (0xffffU 
                                                          != (IData)(vlSelf->tb_matrix__DOT____Vcellinp__dut__rx_timing))) 
                                                      | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__synced)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__ang_done = 0U;
    if (vlSelf->tb_matrix__DOT__rst) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__v2 = 0U;
    }
    if (vlSelf->tb_matrix__DOT__rst) {
        __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__run = 0U;
    } else if (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__busy) {
        if (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__run) {
            if ((1U & (IData)((vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__v 
                               >> 0x3aU)))) {
                vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__u 
                    = (0x7ffffffffffffffULL & (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__u 
                                               - vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__vs));
                __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__v 
                    = (0x7ffffffffffffffULL & (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__v 
                                               + vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__us));
            } else {
                vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__u 
                    = (0x7ffffffffffffffULL & (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__u 
                                               + vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__vs));
                __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__v 
                    = (0x7ffffffffffffffULL & (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__v 
                                               - vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__us));
            }
            __Vtemp_14 = ((1U & (IData)((vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__v 
                                         >> 0x3aU)))
                           ? (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__angle 
                              - ([&]() {
                            __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__11__i 
                                = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__i;
                            __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__11__Vfuncout 
                                = ((0x10U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__11__i))
                                    ? ((8U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__11__i))
                                        ? 0x51U : (
                                                   (4U 
                                                    & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__11__i))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__11__i))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__11__i))
                                                      ? 0x51U
                                                      : 0xa3U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__11__i))
                                                      ? 0x146U
                                                      : 0x28cU))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__11__i))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__11__i))
                                                      ? 0x518U
                                                      : 0xa30U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__11__i))
                                                      ? 0x145fU
                                                      : 0x28beU))))
                                    : ((8U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__11__i))
                                        ? ((4U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__11__i))
                                            ? ((2U 
                                                & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__11__i))
                                                ? (
                                                   (1U 
                                                    & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__11__i))
                                                    ? 0x517dU
                                                    : 0xa2faU)
                                                : (
                                                   (1U 
                                                    & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__11__i))
                                                    ? 0x145f3U
                                                    : 0x28be6U))
                                            : ((2U 
                                                & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__11__i))
                                                ? (
                                                   (1U 
                                                    & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__11__i))
                                                    ? 0x517ccU
                                                    : 0xa2f98U)
                                                : (
                                                   (1U 
                                                    & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__11__i))
                                                    ? 0x145f2fU
                                                    : 0x28be53U)))
                                        : ((4U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__11__i))
                                            ? ((2U 
                                                & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__11__i))
                                                ? (
                                                   (1U 
                                                    & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__11__i))
                                                    ? 0x517c55U
                                                    : 0xa2f61eU)
                                                : (
                                                   (1U 
                                                    & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__11__i))
                                                    ? 0x145d7e1U
                                                    : 0x28b0d43U))
                                            : ((2U 
                                                & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__11__i))
                                                ? (
                                                   (1U 
                                                    & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__11__i))
                                                    ? 0x51111d4U
                                                    : 0x9fb385bU)
                                                : (
                                                   (1U 
                                                    & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__11__i))
                                                    ? 0x12e4051eU
                                                    : 0x20000000U)))));
                        }(), __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__11__Vfuncout))
                           : (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__angle 
                              + ([&]() {
                            __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__12__i 
                                = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__i;
                            __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__12__Vfuncout 
                                = ((0x10U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__12__i))
                                    ? ((8U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__12__i))
                                        ? 0x51U : (
                                                   (4U 
                                                    & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__12__i))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__12__i))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__12__i))
                                                      ? 0x51U
                                                      : 0xa3U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__12__i))
                                                      ? 0x146U
                                                      : 0x28cU))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__12__i))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__12__i))
                                                      ? 0x518U
                                                      : 0xa30U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__12__i))
                                                      ? 0x145fU
                                                      : 0x28beU))))
                                    : ((8U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__12__i))
                                        ? ((4U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__12__i))
                                            ? ((2U 
                                                & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__12__i))
                                                ? (
                                                   (1U 
                                                    & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__12__i))
                                                    ? 0x517dU
                                                    : 0xa2faU)
                                                : (
                                                   (1U 
                                                    & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__12__i))
                                                    ? 0x145f3U
                                                    : 0x28be6U))
                                            : ((2U 
                                                & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__12__i))
                                                ? (
                                                   (1U 
                                                    & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__12__i))
                                                    ? 0x517ccU
                                                    : 0xa2f98U)
                                                : (
                                                   (1U 
                                                    & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__12__i))
                                                    ? 0x145f2fU
                                                    : 0x28be53U)))
                                        : ((4U & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__12__i))
                                            ? ((2U 
                                                & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__12__i))
                                                ? (
                                                   (1U 
                                                    & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__12__i))
                                                    ? 0x517c55U
                                                    : 0xa2f61eU)
                                                : (
                                                   (1U 
                                                    & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__12__i))
                                                    ? 0x145d7e1U
                                                    : 0x28b0d43U))
                                            : ((2U 
                                                & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__12__i))
                                                ? (
                                                   (1U 
                                                    & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__12__i))
                                                    ? 0x51111d4U
                                                    : 0x9fb385bU)
                                                : (
                                                   (1U 
                                                    & (IData)(__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__12__i))
                                                    ? 0x12e4051eU
                                                    : 0x20000000U)))));
                        }(), __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__atan__12__Vfuncout)));
            vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__angle 
                = __Vtemp_14;
            __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__i 
                = (0x1fU & ((IData)(1U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__i)));
            if ((0x17U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__i))) {
                __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__run = 0U;
                vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__ang_done = 1U;
            }
        }
    } else if (((3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state)) 
                & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_valid))) {
        __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__run = 1U;
        __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__i = 0U;
        if ((1U & (IData)((vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_re 
                           >> 0x24U)))) {
            vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__u 
                = (0x7ffffffffffffffULL & (- vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__x0));
            __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__v 
                = (0x7ffffffffffffffULL & (- vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__y0));
        } else {
            vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__u 
                = (0x7ffffffffffffffULL & vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__x0);
            __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__v 
                = (0x7ffffffffffffffULL & vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__y0);
        }
        vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__angle 
            = ((IData)((vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_re 
                        >> 0x24U)) << 0x1fU);
    }
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__fold__17__ph 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__ph;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__fold__17__Vfuncout 
        = (0x1ffffU & ((0x40000000U & __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__fold__17__ph)
                        ? ((IData)(0x10000U) - (0xffffU 
                                                & (__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__fold__17__ph 
                                                   >> 0xeU)))
                        : (0xffffU & (__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__fold__17__ph 
                                      >> 0xeU))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__rc 
        = __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__fold__17__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__fold__18__ph 
        = (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__ph 
           - (IData)(0x40000000U));
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__fold__18__Vfuncout 
        = (0x1ffffU & ((0x40000000U & __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__fold__18__ph)
                        ? ((IData)(0x10000U) - (0xffffU 
                                                & (__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__fold__18__ph 
                                                   >> 0xeU)))
                        : (0xffffU & (__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__fold__18__ph 
                                      >> 0xeU))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__rs 
        = __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__fold__18__Vfuncout;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__inc2 
        = ((vlSelf->tb_matrix__DOT__tap_rdata[1U] << 0x10U) 
           | (vlSelf->tb_matrix__DOT__tap_rdata[0U] 
              >> 0x10U));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__t2 
        = (0xffffU & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__t1) 
                      + (0x7fU & ((4U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))
                                   ? (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__xm)
                                   : (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__c1)))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__cj = 1U;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__first 
        = (0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__o));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__last 
        = (0xfffU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__o));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__p_rr 
        = (0xffffffffffffULL & VL_MULS_QQQ(48, (0xffffffffffffULL 
                                                & VL_EXTENDS_QI(48,24, 
                                                                (0xffffffU 
                                                                 & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_dot__a)))), 
                                           (0xffffffffffffULL 
                                            & VL_EXTENDS_QI(48,24, 
                                                            (0xffffffU 
                                                             & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z))))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__p_ii 
        = (0xffffffffffffULL & VL_MULS_QQQ(48, (0xffffffffffffULL 
                                                & VL_EXTENDS_QI(48,24, 
                                                                (0xffffffU 
                                                                 & (IData)(
                                                                           (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_dot__a 
                                                                            >> 0x18U))))), 
                                           (0xffffffffffffULL 
                                            & VL_EXTENDS_QI(48,24, 
                                                            (0xffffffU 
                                                             & (IData)(
                                                                       (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z 
                                                                        >> 0x18U)))))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__p_ri 
        = (0xffffffffffffULL & VL_MULS_QQQ(48, (0xffffffffffffULL 
                                                & VL_EXTENDS_QI(48,24, 
                                                                (0xffffffU 
                                                                 & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_dot__a)))), 
                                           (0xffffffffffffULL 
                                            & VL_EXTENDS_QI(48,24, 
                                                            (0xffffffU 
                                                             & (IData)(
                                                                       (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z 
                                                                        >> 0x18U)))))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__p_ir 
        = (0xffffffffffffULL & VL_MULS_QQQ(48, (0xffffffffffffULL 
                                                & VL_EXTENDS_QI(48,24, 
                                                                (0xffffffU 
                                                                 & (IData)(
                                                                           (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_dot__a 
                                                                            >> 0x18U))))), 
                                           (0xffffffffffffULL 
                                            & VL_EXTENDS_QI(48,24, 
                                                            (0xffffffU 
                                                             & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z))))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__v 
        = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z_we) 
           & (~ (IData)(vlSelf->tb_matrix__DOT__rst)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__xa 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__xa;
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__weak 
        = ((vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_e
            [vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__lo_b] 
            <= vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_e
            [vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__lo_a])
            ? (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__lo_b)
            : (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__lo_a));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__run 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__run;
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__v 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__v;
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__i 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__i;
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__state;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__o 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__o;
    vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__v1 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__issue;
    if (vlSelf->tb_matrix__DOT__rst) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__v1 = 0U;
        __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__state = 0U;
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__v1 = 0U;
    } else {
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__v1 
            = (1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__state));
        if (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_we) {
            __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__out 
                = (0xfffU & ((IData)(1U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__out)));
        }
        if ((0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__state))) {
            if (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__go) 
                 & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__is_chan))) {
                __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__state = 1U;
                __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__cnt = 0U;
                __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__out = 0U;
                __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__p = 0U;
                __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__col_t 
                    = (0xffffU & ((IData)(0x10U) + 
                                  ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__rx_tr)
                                    ? 0x1000U : 0U)));
            }
        } else if ((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__state))) {
            if (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__last_tap) {
                __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__p = 0U;
                __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__cnt 
                    = (0xfffU & ((IData)(1U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__cnt)));
                if ((0x7fU == (0x7fU & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__cnt)))) {
                    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__col_t 
                        = (0xffffU & ((IData)(0x90U) 
                                      + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__col_t)));
                }
                if ((0xfffU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__cnt))) {
                    __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__state = 2U;
                }
            } else {
                __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__p 
                    = (3U & ((IData)(1U) + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__p)));
            }
        } else if ((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__state))) {
            if (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_we) 
                 & (0xfffU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__out)))) {
                __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__state = 3U;
            }
        } else {
            __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__state = 0U;
        }
    }
    vlSelf->tb_matrix__DOT__dut__DOT__rx_rdata = ((0x221fU 
                                                   >= (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rx_raddr))
                                                   ? 
                                                  vlSelf->tb_matrix__DOT__dut__DOT__rx_ram__DOT__mem
                                                  [vlSelf->tb_matrix__DOT__dut__DOT__rx_raddr]
                                                   : 0U);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__busy 
        = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__ang_done) 
           | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__run));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__weak_c 
        = ((0x1fffffffffc0000ULL & (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__u 
                                    >> 2U)) < (0x1ffffffffffffffULL 
                                               & (0x62ceULL 
                                                  * vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__thr)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__vs 
        = (0x7ffffffffffffffULL & VL_SHIFTRS_QQI(59,59,5, vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__v, (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__i)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__us 
        = (0x7ffffffffffffffULL & VL_SHIFTRS_QQI(59,59,5, vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__u, (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__i)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT____VdfgTmp_h354d62a4__0 
        = ((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state)) 
           | (2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state)));
    if (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_mac__DOT__v) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_re 
            = (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_mac__DOT__first)
                 ? 0ULL : vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_re) 
               + VL_EXTENDS_QQ(64,49, (0x1ffffffffffffULL 
                                       & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_mac__DOT__cj)
                                           ? (VL_EXTENDS_QQ(49,48, vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_mac__DOT__p_rr) 
                                              + VL_EXTENDS_QQ(49,48, vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_mac__DOT__p_ii))
                                           : (VL_EXTENDS_QQ(49,48, vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_mac__DOT__p_rr) 
                                              - VL_EXTENDS_QQ(49,48, vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_mac__DOT__p_ii))))));
        vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_im 
            = (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_mac__DOT__first)
                 ? 0ULL : vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_im) 
               + VL_EXTENDS_QQ(64,49, (0x1ffffffffffffULL 
                                       & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_mac__DOT__cj)
                                           ? (VL_EXTENDS_QQ(49,48, vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_mac__DOT__p_ri) 
                                              - VL_EXTENDS_QQ(49,48, vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_mac__DOT__p_ir))
                                           : (VL_EXTENDS_QQ(49,48, vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_mac__DOT__p_ri) 
                                              + VL_EXTENDS_QQ(49,48, vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_mac__DOT__p_ir))))));
    }
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_valid 
        = (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_mac__DOT__v) 
            & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_mac__DOT__last)) 
           & (~ (IData)(vlSelf->tb_matrix__DOT__rst)));
    vlSelf->tb_matrix__DOT__tap_rdata[0U] = vlSelf->tb_matrix__DOT__dut__DOT__tap_ram__DOT__mem
        [((5U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))
           ? (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__p)
           : (IData)(vlSelf->tb_matrix__DOT__raddr))][0U];
    vlSelf->tb_matrix__DOT__tap_rdata[1U] = vlSelf->tb_matrix__DOT__dut__DOT__tap_ram__DOT__mem
        [((5U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))
           ? (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__p)
           : (IData)(vlSelf->tb_matrix__DOT__raddr))][1U];
    vlSelf->tb_matrix__DOT__tap_rdata[2U] = vlSelf->tb_matrix__DOT__dut__DOT__tap_ram__DOT__mem
        [((5U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))
           ? (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__p)
           : (IData)(vlSelf->tb_matrix__DOT__raddr))][2U];
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__c1 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__cnt;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__t1 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__col_t;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__f1 
        = (0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__p));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z 
        = (((QData)((IData)((0xffffffU & vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rq))) 
            << 0x18U) | (QData)((IData)((0xffffffU 
                                         & vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__ri))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z_we 
        = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__v) 
           & (~ (IData)(vlSelf->tb_matrix__DOT__rst)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z_sat 
        = (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__v) 
            & (~ (IData)(vlSelf->tb_matrix__DOT__rst))) 
           & ((vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__ri 
               | vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rq) 
              >> 0x18U));
    vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__issue 
        = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__run) 
           & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__cnt) 
              != ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__noise)
                   ? 0x200U : 0x10U)));
    if (__Vdlyvset__tb_matrix__DOT__dut__DOT__rx_ram__DOT__mem__v0) {
        vlSelf->tb_matrix__DOT__dut__DOT__rx_ram__DOT__mem[__Vdlyvdim0__tb_matrix__DOT__dut__DOT__rx_ram__DOT__mem__v0] 
            = __Vdlyvval__tb_matrix__DOT__dut__DOT__rx_ram__DOT__mem__v0;
    }
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__issue 
        = (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT____VdfgTmp_h354d62a4__0) 
            | ((3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state)) 
               | (5U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state)))) 
           & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__cnt) 
              != ((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state))
                   ? 0x200U : 0x10U)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__d 
        = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT____VdfgTmp_h354d62a4__0)
            ? (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__scan)
            : vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_d
           [vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__tap]);
    if (__Vdlyvset__tb_matrix__DOT__dut__DOT__tap_ram__DOT__mem__v0) {
        vlSelf->tb_matrix__DOT__dut__DOT__tap_ram__DOT__mem[__Vdlyvdim0__tb_matrix__DOT__dut__DOT__tap_ram__DOT__mem__v0][0U] 
            = __Vdlyvval__tb_matrix__DOT__dut__DOT__tap_ram__DOT__mem__v0[0U];
        vlSelf->tb_matrix__DOT__dut__DOT__tap_ram__DOT__mem[__Vdlyvdim0__tb_matrix__DOT__dut__DOT__tap_ram__DOT__mem__v0][1U] 
            = __Vdlyvval__tb_matrix__DOT__dut__DOT__tap_ram__DOT__mem__v0[1U];
        vlSelf->tb_matrix__DOT__dut__DOT__tap_ram__DOT__mem[__Vdlyvdim0__tb_matrix__DOT__dut__DOT__tap_ram__DOT__mem__v0][2U] 
            = __Vdlyvval__tb_matrix__DOT__dut__DOT__tap_ram__DOT__mem__v0[2U];
    }
    vlSelf->tb_matrix__DOT__dut__DOT__rstate = __Vdly__tb_matrix__DOT__dut__DOT__rstate;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__state 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__state;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__cnt 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__cnt;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__col_t 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__col_t;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__go 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__go;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__p 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__p;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__out 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__out;
    if (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__s) {
        __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__23__v 
            = (0x3ffffffffffffffULL & (VL_EXTENDS_QQ(58,40, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__ai) 
                                       - VL_EXTENDS_QQ(58,57, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__pi)));
        __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__24__v 
            = (0x3ffffffffffffffULL & (VL_EXTENDS_QQ(58,40, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__aq) 
                                       - VL_EXTENDS_QQ(58,57, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__pq)));
    } else {
        __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__23__v 
            = (0x3ffffffffffffffULL & (VL_EXTENDS_QQ(58,40, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__ai) 
                                       + VL_EXTENDS_QQ(58,57, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__pi)));
        __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__24__v 
            = (0x3ffffffffffffffULL & (VL_EXTENDS_QQ(58,40, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__aq) 
                                       + VL_EXTENDS_QQ(58,57, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__pq)));
    }
    tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__Vstatic__q 
        = (0x3ffffffffffffffULL & VL_SHIFTRS_QQI(58,58,32, __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__23__v, 0x10U));
    if ((IData)(((__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__23__v 
                  >> 0xfU) & (0ULL != (0x17fffULL & __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__23__v))))) {
        tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__Vstatic__q 
            = (0x3ffffffffffffffULL & (1ULL + tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__Vstatic__q));
    }
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__23__Vfuncout 
        = (VL_LTS_IQQ(58, 0x7fffffULL, tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__Vstatic__q)
            ? 0x17fffffU : (VL_GTS_IQQ(58, 0x3ffffffff800000ULL, tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__Vstatic__q)
                             ? 0x1800000U : (0xffffffU 
                                             & (IData)(tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__Vstatic__q))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__ri 
        = __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__23__Vfuncout;
    tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__Vstatic__q 
        = (0x3ffffffffffffffULL & VL_SHIFTRS_QQI(58,58,32, __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__24__v, 0x10U));
    if ((IData)(((__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__24__v 
                  >> 0xfU) & (0ULL != (0x17fffULL & __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__24__v))))) {
        tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__Vstatic__q 
            = (0x3ffffffffffffffULL & (1ULL + tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__Vstatic__q));
    }
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__24__Vfuncout 
        = (VL_LTS_IQQ(58, 0x7fffffULL, tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__Vstatic__q)
            ? 0x17fffffU : (VL_GTS_IQQ(58, 0x3ffffffff800000ULL, tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__Vstatic__q)
                             ? 0x1800000U : (0xffffffU 
                                             & (IData)(tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__Vstatic__q))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rq 
        = __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rs16__24__Vfuncout;
    vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__summed 
        = ((~ ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__issue) 
               | ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__v1) 
                  | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__v2)))) 
           & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__run));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gq 
        = (0x1fffffffffffULL & ((vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_im 
                                 >> 0x13U) + (QData)((IData)(
                                                             ((vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_im 
                                                               >> 0x12U) 
                                                              & (0ULL 
                                                                 != 
                                                                 (0xbffffULL 
                                                                  & vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_im)))))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__y0 
        = (((QData)((IData)((3U & (- (IData)((1U & (IData)(
                                                           (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_im 
                                                            >> 0x24U)))))))) 
            << 0x39U) | (0x1fffffffff00000ULL & (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_im 
                                                 << 0x14U)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_mac__DOT__cj = 1U;
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gi 
        = (0x1fffffffffffULL & ((vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_re 
                                 >> 0x13U) + (QData)((IData)(
                                                             ((vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_re 
                                                               >> 0x12U) 
                                                              & (0ULL 
                                                                 != 
                                                                 (0xbffffULL 
                                                                  & vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_re)))))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__x0 
        = (((QData)((IData)((3U & (- (IData)((1U & (IData)(
                                                           (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_re 
                                                            >> 0x24U)))))))) 
            << 0x39U) | (0x1fffffffff00000ULL & (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_re 
                                                 << 0x14U)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__hit 
        = ((0x7fffffffff0ULL & (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_re 
                                << 4U)) > vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__thr);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_mac__DOT__first 
        = (1U & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__first) 
                 >> 3U));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_mac__DOT__last 
        = (1U & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__last) 
                 >> 3U));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_mac__DOT__p_rr 
        = (0xffffffffffffULL & VL_MULS_QQQ(48, (0xffffffffffffULL 
                                                & VL_EXTENDS_QI(48,24, 
                                                                (0xffffffU 
                                                                 & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT____Vcellinp__u_mac__a)))), 
                                           (0xffffffffffffULL 
                                            & VL_EXTENDS_QI(48,24, 
                                                            (0xffffffU 
                                                             & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT____Vcellinp__u_mac__b))))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_mac__DOT__p_ii 
        = (0xffffffffffffULL & VL_MULS_QQQ(48, (0xffffffffffffULL 
                                                & VL_EXTENDS_QI(48,24, 
                                                                (0xffffffU 
                                                                 & (IData)(
                                                                           (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT____Vcellinp__u_mac__a 
                                                                            >> 0x18U))))), 
                                           (0xffffffffffffULL 
                                            & VL_EXTENDS_QI(48,24, 
                                                            (0xffffffU 
                                                             & (IData)(
                                                                       (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT____Vcellinp__u_mac__b 
                                                                        >> 0x18U)))))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_mac__DOT__p_ri 
        = (0xffffffffffffULL & VL_MULS_QQQ(48, (0xffffffffffffULL 
                                                & VL_EXTENDS_QI(48,24, 
                                                                (0xffffffU 
                                                                 & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT____Vcellinp__u_mac__a)))), 
                                           (0xffffffffffffULL 
                                            & VL_EXTENDS_QI(48,24, 
                                                            (0xffffffU 
                                                             & (IData)(
                                                                       (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT____Vcellinp__u_mac__b 
                                                                        >> 0x18U)))))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_mac__DOT__p_ir 
        = (0xffffffffffffULL & VL_MULS_QQQ(48, (0xffffffffffffULL 
                                                & VL_EXTENDS_QI(48,24, 
                                                                (0xffffffU 
                                                                 & (IData)(
                                                                           (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT____Vcellinp__u_mac__a 
                                                                            >> 0x18U))))), 
                                           (0xffffffffffffULL 
                                            & VL_EXTENDS_QI(48,24, 
                                                            (0xffffffU 
                                                             & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT____Vcellinp__u_mac__b))))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_mac__DOT__v 
        = (IData)((((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__v) 
                    >> 3U) & (~ (IData)(vlSelf->tb_matrix__DOT__rst))));
    vlSelf->tb_matrix__DOT__dut__DOT__solving = (5U 
                                                 == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate));
    vlSelf->tb_matrix__DOT__dut__DOT____VdfgTmp_h1b1d9674__0 
        = ((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate)) 
           & (3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__state)));
    vlSelf->tb_matrix__DOT__dut__DOT__synced = ((6U 
                                                 == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate)) 
                                                & ((~ (IData)(vlSelf->tb_matrix__DOT__dut__DOT__fs_fail)) 
                                                   & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__fs_done)));
    vlSelf->tb_matrix__DOT__dut__DOT__measured = ((7U 
                                                   == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate)) 
                                                  & ((~ (IData)(vlSelf->tb_matrix__DOT__dut__DOT__est_fail)) 
                                                     & (7U 
                                                        == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state))));
    vlSelf->tb_matrix__DOT__dut__DOT__rx_raddr = (0x3fffU 
                                                  & ((6U 
                                                      == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))
                                                      ? 
                                                     ((0xf00U 
                                                       & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__cnt) 
                                                          << 8U)) 
                                                      | ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__noise)
                                                          ? 
                                                         (0x40U 
                                                          | (0x1fU 
                                                             & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__cnt) 
                                                                >> 4U)))
                                                          : (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__d)))
                                                      : 
                                                     ((7U 
                                                       == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))
                                                       ? 
                                                      ((0xf00U 
                                                        & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__cnt) 
                                                           << 8U)) 
                                                       | (0xffU 
                                                          & ((1U 
                                                              == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state))
                                                              ? 
                                                             (0x40U 
                                                              | (0x1fU 
                                                                 & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__cnt) 
                                                                    >> 4U)))
                                                              : 
                                                             ((0x1fU 
                                                               & (IData)(vlSelf->tb_matrix__DOT__sync_offset)) 
                                                              + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__d)))))
                                                       : (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__ptr))));
    vlSelf->tb_matrix__DOT__dut__DOT__f_ssof = ((0U 
                                                 != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))
                                                 ? 
                                                ((2U 
                                                  == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state)) 
                                                 & (0U 
                                                    == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__col)))
                                                 : 
                                                ((2U 
                                                  == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state)) 
                                                 & (0U 
                                                    == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__col))));
    vlSelf->tb_matrix__DOT__dut__DOT__t_sv = ((0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate)) 
                                              & (4U 
                                                 == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__state)));
    vlSelf->tb_matrix__DOT__dut__DOT__r_sv = ((4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__state)) 
                                              & (0U 
                                                 != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate)));
    vlSelf->tb_matrix__DOT__dut__DOT__idle = ((0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tstate)) 
                                              & (0U 
                                                 == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__last_tap 
        = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__p) 
           == (7U & ((IData)(vlSelf->tb_matrix__DOT__tap_count) 
                     - (IData)(1U))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_waddr 
        = ((0xfe0U & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__out) 
                      << 5U)) | (0x1fU & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__out) 
                                          >> 7U)));
    if (vlSelf->tb_matrix__DOT__dut__DOT__go_rx) {
        vlSelf->tb_matrix__DOT__dut__DOT__rx_tr = (1U 
                                                   & vlSelf->tb_matrix__DOT__train);
    }
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_we 
        = ((1U & (~ (IData)(vlSelf->tb_matrix__DOT__rst))) 
           && (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__mac_valid));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__v 
        = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__v1) 
           & (~ (IData)(vlSelf->tb_matrix__DOT__rst)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__first 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__first;
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__last 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__last;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__wide__2__w 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__z4;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__wide__2__Vfuncout 
        = (((QData)((IData)((((- (IData)((__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__wide__2__w 
                                          >> 0x1fU))) 
                              << 0x18U) | ((0xffff00U 
                                            & (__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__wide__2__w 
                                               >> 8U)) 
                                           | (0xffU 
                                              & (- (IData)(
                                                           (1U 
                                                            & (__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__wide__2__w 
                                                               >> 0xfU))))))))) 
            << 0x10U) | (QData)((IData)((0xffffU & __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__wide__2__w))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT____Vcellinp__u_mac__b 
        = __Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__wide__2__Vfuncout;
    vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__grid_ram__a_addr 
        = ((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tstate))
            ? (IData)(vlSelf->tb_matrix__DOT__dut__DOT__map_index)
            : ((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))
                ? (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__m) 
                    << 5U) | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__n))
                : ((5U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))
                    ? (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__o)
                    : ((0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))
                        ? (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__row) 
                            << 5U) | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__col))
                        : (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__row) 
                            << 5U) | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__col))))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT____Vcellinp__u_mac__a 
        = ((5U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state))
            ? (((QData)((IData)((0x3fU & (- (IData)(
                                                    (1U 
                                                     & (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__s 
                                                        >> 0x11U))))))) 
                << 0x2aU) | (((QData)((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__s)) 
                              << 0x18U) | (QData)((IData)(
                                                          ((0xfc0000U 
                                                            & ((- (IData)(
                                                                          (1U 
                                                                           & (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__c 
                                                                              >> 0x11U)))) 
                                                               << 0x12U)) 
                                                           | vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__c)))))
            : ((3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state))
                ? ([&]() {
                    vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__wide__3__w 
                        = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__z5;
                    vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__wide__3__Vfuncout 
                        = (((QData)((IData)((((- (IData)(
                                                         (vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__wide__3__w 
                                                          >> 0x1fU))) 
                                              << 0x18U) 
                                             | ((0xffff00U 
                                                 & (vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__wide__3__w 
                                                    >> 8U)) 
                                                | (0xffU 
                                                   & (- (IData)(
                                                                (1U 
                                                                 & (vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__wide__3__w 
                                                                    >> 0xfU))))))))) 
                            << 0x10U) | (QData)((IData)(
                                                        (0xffffU 
                                                         & vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__wide__3__w))));
                }(), vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__wide__3__Vfuncout)
                : ([&]() {
                    vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__wide__4__w 
                        = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__z4;
                    vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__wide__4__Vfuncout 
                        = (((QData)((IData)((((- (IData)(
                                                         (vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__wide__4__w 
                                                          >> 0x1fU))) 
                                              << 0x18U) 
                                             | ((0xffff00U 
                                                 & (vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__wide__4__w 
                                                    >> 8U)) 
                                                | (0xffU 
                                                   & (- (IData)(
                                                                (1U 
                                                                 & (vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__wide__4__w 
                                                                    >> 0xfU))))))))) 
                            << 0x10U) | (QData)((IData)(
                                                        (0xffffU 
                                                         & vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__wide__4__w))));
                }(), vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__wide__4__Vfuncout)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__v 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_est__DOT__v;
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__widx 
        = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__f_ssof)
            ? 0U : (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__v1 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__v1;
    if (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_mac__DOT__v) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__mac_re 
            = (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_mac__DOT__first)
                 ? 0ULL : vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__mac_re) 
               + VL_EXTENDS_QQ(64,49, (0x1ffffffffffffULL 
                                       & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_mac__DOT__cj)
                                           ? (VL_EXTENDS_QQ(49,48, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_mac__DOT__p_rr) 
                                              + VL_EXTENDS_QQ(49,48, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_mac__DOT__p_ii))
                                           : (VL_EXTENDS_QQ(49,48, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_mac__DOT__p_rr) 
                                              - VL_EXTENDS_QQ(49,48, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_mac__DOT__p_ii))))));
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__mac_im 
            = (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_mac__DOT__first)
                 ? 0ULL : vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__mac_im) 
               + VL_EXTENDS_QQ(64,49, (0x1ffffffffffffULL 
                                       & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_mac__DOT__cj)
                                           ? (VL_EXTENDS_QQ(49,48, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_mac__DOT__p_ri) 
                                              - VL_EXTENDS_QQ(49,48, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_mac__DOT__p_ir))
                                           : (VL_EXTENDS_QQ(49,48, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_mac__DOT__p_ri) 
                                              + VL_EXTENDS_QQ(49,48, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_mac__DOT__p_ir))))));
    }
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__mac_valid 
        = (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_mac__DOT__v) 
            & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_mac__DOT__last)) 
           & (~ (IData)(vlSelf->tb_matrix__DOT__rst)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_mac__DOT__first 
        = (1U & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__f) 
                 >> 6U));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_mac__DOT__last 
        = (1U & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__l) 
                 >> 6U));
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__15__v 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__mac_re;
    tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__q 
        = VL_SHIFTRS_QQI(64,64,32, __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__15__v, 0x12U);
    tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__half 
        = (1U & (IData)((__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__15__v 
                         >> 0x11U)));
    tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__rest 
        = (0U != (0x1ffffULL & __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__15__v));
    if (((IData)(tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__half) 
         & ((IData)(tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__rest) 
            | (IData)(tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__q)))) {
        tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__q 
            = (1ULL + tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__q);
    }
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__15__Vfuncout 
        = (VL_LTS_IQQ(64, 0x7fffffULL, tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__q)
            ? 0x17fffffU : (VL_GTS_IQQ(64, 0xffffffffff800000ULL, tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__q)
                             ? 0x1800000U : (0xffffffU 
                                             & (IData)(tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__q))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__yi 
        = __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__15__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__16__v 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__mac_im;
    tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__q 
        = VL_SHIFTRS_QQI(64,64,32, __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__16__v, 0x12U);
    tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__half 
        = (1U & (IData)((__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__16__v 
                         >> 0x11U)));
    tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__rest 
        = (0U != (0x1ffffULL & __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__16__v));
    if (((IData)(tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__half) 
         & ((IData)(tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__rest) 
            | (IData)(tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__q)))) {
        tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__q 
            = (1ULL + tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__q);
    }
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__16__Vfuncout 
        = (VL_LTS_IQQ(64, 0x7fffffULL, tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__q)
            ? 0x17fffffU : (VL_GTS_IQQ(64, 0xffffffffff800000ULL, tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__q)
                             ? 0x1800000U : (0xffffffU 
                                             & (IData)(tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__q))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__yq 
        = __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__16__Vfuncout;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_mac__DOT__p_rr 
        = (0xffffffffffffULL & VL_MULS_QQQ(48, (0xffffffffffffULL 
                                                & VL_EXTENDS_QI(48,24, 
                                                                (0xffffffU 
                                                                 & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__w8)))), 
                                           (0xffffffffffffULL 
                                            & VL_EXTENDS_QI(48,24, 
                                                            (0xffffffU 
                                                             & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_chan__x_rdata))))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_mac__DOT__p_ii 
        = (0xffffffffffffULL & VL_MULS_QQQ(48, (0xffffffffffffULL 
                                                & VL_EXTENDS_QI(48,24, 
                                                                (0xffffffU 
                                                                 & (IData)(
                                                                           (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__w8 
                                                                            >> 0x18U))))), 
                                           (0xffffffffffffULL 
                                            & VL_EXTENDS_QI(48,24, 
                                                            (0xffffffU 
                                                             & (IData)(
                                                                       (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_chan__x_rdata 
                                                                        >> 0x18U)))))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_mac__DOT__p_ri 
        = (0xffffffffffffULL & VL_MULS_QQQ(48, (0xffffffffffffULL 
                                                & VL_EXTENDS_QI(48,24, 
                                                                (0xffffffU 
                                                                 & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__w8)))), 
                                           (0xffffffffffffULL 
                                            & VL_EXTENDS_QI(48,24, 
                                                            (0xffffffU 
                                                             & (IData)(
                                                                       (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_chan__x_rdata 
                                                                        >> 0x18U)))))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_mac__DOT__p_ir 
        = (0xffffffffffffULL & VL_MULS_QQQ(48, (0xffffffffffffULL 
                                                & VL_EXTENDS_QI(48,24, 
                                                                (0xffffffU 
                                                                 & (IData)(
                                                                           (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__w8 
                                                                            >> 0x18U))))), 
                                           (0xffffffffffffULL 
                                            & VL_EXTENDS_QI(48,24, 
                                                            (0xffffffU 
                                                             & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_chan__x_rdata))))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_mac__DOT__v 
        = (IData)((((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__v) 
                    >> 6U) & (~ (IData)(vlSelf->tb_matrix__DOT__rst))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_mac__DOT__cj 
        = (4U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__f 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__f;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__l 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__l;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__v 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__v;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state 
        = __Vdly__tb_matrix__DOT__dut__DOT__u_cg__DOT__state;
    if ((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tstate))) {
        vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__grid_ram__a_wdata 
            = vlSelf->tb_matrix__DOT__dut__DOT__map_data;
        vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__grid_ram__a_we 
            = vlSelf->tb_matrix__DOT__dut__DOT__map_valid;
    } else if ((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))) {
        vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__grid_ram__a_wdata 
            = (((QData)((IData)((0xfU & (- (IData)(
                                                   (vlSelf->tb_matrix__DOT__dut__DOT__rx_rdata 
                                                    >> 0x1fU)))))) 
                << 0x2cU) | (((QData)((IData)((vlSelf->tb_matrix__DOT__dut__DOT__rx_rdata 
                                               >> 0x10U))) 
                              << 0x1cU) | (QData)((IData)(
                                                          ((0xf00000U 
                                                            & ((- (IData)(
                                                                          (1U 
                                                                           & (vlSelf->tb_matrix__DOT__dut__DOT__rx_rdata 
                                                                              >> 0xfU)))) 
                                                               << 0x14U)) 
                                                           | (0xffff0U 
                                                              & (vlSelf->tb_matrix__DOT__dut__DOT__rx_rdata 
                                                                 << 4U)))))));
        vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__grid_ram__a_we 
            = (2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__state));
    } else if ((5U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))) {
        vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__grid_ram__a_wdata 
            = ((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))
                ? 0ULL : vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z);
        vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__grid_ram__a_we 
            = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z_we) 
               & ((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state)) 
                  | (8U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))));
    } else {
        vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__grid_ram__a_wdata 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem
            [vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt];
        vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__grid_ram__a_we 
            = ((0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))
                ? ((3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state)) 
                   & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__r_sv))
                : ((3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state)) 
                   & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__t_sv)));
    }
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__w8 
        = (((QData)((IData)((0xffffffU & vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__wq))) 
            << 0x18U) | (QData)((IData)((0xffffffU 
                                         & vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__wi))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__is_pass 
        = ((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state)) 
           | ((6U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state)) 
              | ((8U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state)) 
                 | ((9U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state)) 
                    | (0xcU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__is_div 
        = ((7U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state)) 
           | (0xbU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__is_chan 
        = ((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state)) 
           | ((4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state)) 
              | (5U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__p_ram__a_we 
        = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z_we) 
           & ((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state)) 
              | (0xcU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__t_ram__a_we 
        = ((4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state)) 
           & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_we));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_alu__k 
        = ((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))
            ? 0U : ((6U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))
                     ? 1U : vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__quot));
    if ((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__r_ram__a_we 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_we;
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__r_ram__a_addr 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_waddr;
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__r_ram__a_wdata 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_wdata;
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_chan__x_rdata 
            = vlSelf->tb_matrix__DOT__dut__DOT__grid_b;
    } else {
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__r_ram__a_we 
            = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z_we) 
               & (9U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state)));
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__r_ram__a_addr 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__o;
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__r_ram__a_wdata 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z;
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_chan__x_rdata 
            = ((4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))
                ? vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__p_q
                : vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__t_q);
    }
    if ((5U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__q_ram__a_we 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_we;
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__q_ram__a_addr 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_waddr;
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__q_ram__a_wdata 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_wdata;
    } else {
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__q_ram__a_we 
            = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z_we) 
               & (6U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state)));
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__q_ram__a_addr 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__o;
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__q_ram__a_wdata 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z;
    }
    if ((6U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_dot__a 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__p3;
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_alu__a 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__q_q;
    } else {
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_dot__a 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z;
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_alu__a 
            = ((8U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))
                ? vlSelf->tb_matrix__DOT__dut__DOT__grid_b
                : vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__r_q);
    }
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__xm 
        = (0x7fU & ((4U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))
                     ? ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__c1) 
                        + vlSelf->tb_matrix__DOT__tap_rdata[0U])
                     : ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__c1) 
                        - vlSelf->tb_matrix__DOT__tap_rdata[0U])));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_alu__b 
        = ((9U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))
            ? vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__q_q
            : ((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))
                ? vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__r_q
                : vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__p_q));
    if ((7U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_div__num 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__rho;
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_div__den 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__acc;
    } else {
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_div__num 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__acc;
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_div__den 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__rho;
    }
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__14__v 
        = (VL_EXTENDS_QQ(64,34, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__p_is) 
           + VL_EXTENDS_QQ(64,34, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__p_qc));
    tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__q 
        = VL_SHIFTRS_QQI(64,64,32, __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__14__v, 0xcU);
    tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__half 
        = (1U & (IData)((__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__14__v 
                         >> 0xbU)));
    tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__rest 
        = (0U != (0x7ffULL & __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__14__v));
    if (((IData)(tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__half) 
         & ((IData)(tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__rest) 
            | (IData)(tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__q)))) {
        tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__q 
            = (1ULL + tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__q);
    }
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__14__Vfuncout 
        = (VL_LTS_IQQ(64, 0x7fffffULL, tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__q)
            ? 0x17fffffU : (VL_GTS_IQQ(64, 0xffffffffff800000ULL, tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__q)
                             ? 0x1800000U : (0xffffffU 
                                             & (IData)(tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__q))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__wq 
        = __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__14__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__13__v 
        = (VL_EXTENDS_QQ(64,34, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__p_ic) 
           - VL_EXTENDS_QQ(64,34, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__p_qs));
    tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__q 
        = VL_SHIFTRS_QQI(64,64,32, __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__13__v, 0xcU);
    tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__half 
        = (1U & (IData)((__Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__13__v 
                         >> 0xbU)));
    tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__rest 
        = (0U != (0x7ffULL & __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__13__v));
    if (((IData)(tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__half) 
         & ((IData)(tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__rest) 
            | (IData)(tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__q)))) {
        tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__q 
            = (1ULL + tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__q);
    }
    __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__13__Vfuncout 
        = (VL_LTS_IQQ(64, 0x7fffffULL, tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__q)
            ? 0x17fffffU : (VL_GTS_IQQ(64, 0xffffffffff800000ULL, tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__q)
                             ? 0x1800000U : (0xffffffU 
                                             & (IData)(tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__Vstatic__q))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__wi 
        = __Vfunc_tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__rs__13__Vfuncout;
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__bad 
        = VL_GTES_IQQ(64, VL_SHIFTRS_QQI(64,64,32, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_div__num, 0x10U), vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_div__den);
}

VL_INLINE_OPT void Vtb_matrix___024root___nba_comb__TOP__0(Vtb_matrix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root___nba_comb__TOP__0\n"); );
    // Body
    vlSelf->tb_matrix__DOT____Vcellinp__dut__rxw_wdata 
        = ((0x221fU >= (IData)(vlSelf->tb_matrix__DOT__addr))
            ? vlSelf->tb_matrix__DOT__samples[vlSelf->tb_matrix__DOT__addr]
            : 0U);
}

VL_INLINE_OPT void Vtb_matrix___024root___nba_comb__TOP__1(Vtb_matrix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root___nba_comb__TOP__1\n"); );
    // Body
    vlSelf->tb_matrix__DOT__dut__DOT__tap_we = ((IData)(vlSelf->tb_matrix__DOT__csi_we) 
                                                | (6U 
                                                   == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state)));
    if ((6U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state))) {
        vlSelf->tb_matrix__DOT__dut__DOT__tap_waddr 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__tap;
        vlSelf->tb_matrix__DOT__dut__DOT__tap_wdata[0U] 
            = (((IData)((((QData)((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gain)) 
                          << 0x20U) | (QData)((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__inc)))) 
                << 0x10U) | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__d));
        vlSelf->tb_matrix__DOT__dut__DOT__tap_wdata[1U] 
            = (((IData)((((QData)((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gain)) 
                          << 0x20U) | (QData)((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__inc)))) 
                >> 0x10U) | ((IData)(((((QData)((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gain)) 
                                        << 0x20U) | (QData)((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__inc))) 
                                      >> 0x20U)) << 0x10U));
        vlSelf->tb_matrix__DOT__dut__DOT__tap_wdata[2U] 
            = ((IData)(((((QData)((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gain)) 
                          << 0x20U) | (QData)((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__inc))) 
                        >> 0x20U)) >> 0x10U);
    } else {
        vlSelf->tb_matrix__DOT__dut__DOT__tap_waddr 
            = vlSelf->tb_matrix__DOT__idx;
        vlSelf->tb_matrix__DOT__dut__DOT__tap_wdata[0U] 
            = vlSelf->tb_matrix__DOT__taps[vlSelf->tb_matrix__DOT__idx][0U];
        vlSelf->tb_matrix__DOT__dut__DOT__tap_wdata[1U] 
            = vlSelf->tb_matrix__DOT__taps[vlSelf->tb_matrix__DOT__idx][1U];
        vlSelf->tb_matrix__DOT__dut__DOT__tap_wdata[2U] 
            = vlSelf->tb_matrix__DOT__taps[vlSelf->tb_matrix__DOT__idx][2U];
    }
    vlSelf->tb_matrix__DOT__dut__DOT__go_tx = ((IData)(vlSelf->tb_matrix__DOT__tx_start) 
                                               & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__idle));
    vlSelf->tb_matrix__DOT__dut__DOT__go_rx = ((IData)(vlSelf->tb_matrix__DOT__rx_start) 
                                               & ((~ (IData)(vlSelf->tb_matrix__DOT__tx_start)) 
                                                  & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__idle)));
}

VL_INLINE_OPT void Vtb_matrix___024root___nba_sequent__TOP__1(Vtb_matrix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root___nba_sequent__TOP__1\n"); );
    // Body
    vlSelf->tb_matrix__DOT__dut__DOT__rx_csi_bad = 
        (1U & ((1U == (3U & vlSelf->tb_matrix__DOT__mode))
                ? ((0U == (IData)(vlSelf->tb_matrix__DOT____Vcellinp__dut__csi_count)) 
                   | ((4U < (IData)(vlSelf->tb_matrix__DOT____Vcellinp__dut__csi_count)) 
                      | (0U != ((~ ((IData)(0xfU) << (IData)(vlSelf->tb_matrix__DOT____Vcellinp__dut__csi_count))) 
                                & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tap_bad)))))
                : ((2U == (3U & vlSelf->tb_matrix__DOT__mode))
                    ? (~ vlSelf->tb_matrix__DOT__train)
                    : (0U != (3U & vlSelf->tb_matrix__DOT__mode)))));
    vlSelf->tb_matrix__DOT__dut__DOT__rx_bad = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__rx_sync_bad) 
                                                | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rx_csi_bad));
}

VL_INLINE_OPT void Vtb_matrix___024root___nba_comb__TOP__2(Vtb_matrix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root___nba_comb__TOP__2\n"); );
    // Body
    vlSelf->tb_matrix__DOT__dut__DOT____VdfgTmp_h4ccaf9d3__0 
        = ((~ (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rx_bad)) 
           & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__go_rx));
    vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__u_sync__start 
        = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT____VdfgTmp_h4ccaf9d3__0) 
           & (0xffffU == (IData)(vlSelf->tb_matrix__DOT____Vcellinp__dut__rx_timing)));
}

void Vtb_matrix___024root___eval_nba(Vtb_matrix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root___eval_nba\n"); );
    // Body
    if ((1ULL & vlSelf->__VnbaTriggered.word(0U))) {
        Vtb_matrix___024root___nba_sequent__TOP__0(vlSelf);
        vlSelf->__Vm_traceActivity[4U] = 1U;
    }
    if ((0xeULL & vlSelf->__VnbaTriggered.word(0U))) {
        Vtb_matrix___024root___nba_comb__TOP__0(vlSelf);
    }
    if ((0xfULL & vlSelf->__VnbaTriggered.word(0U))) {
        Vtb_matrix___024root___nba_comb__TOP__1(vlSelf);
        vlSelf->__Vm_traceActivity[5U] = 1U;
    }
    if ((1ULL & vlSelf->__VnbaTriggered.word(0U))) {
        Vtb_matrix___024root___nba_sequent__TOP__1(vlSelf);
    }
    if ((0xfULL & vlSelf->__VnbaTriggered.word(0U))) {
        Vtb_matrix___024root___nba_comb__TOP__2(vlSelf);
    }
}

void Vtb_matrix___024root___timing_resume(Vtb_matrix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root___timing_resume\n"); );
    // Body
    if ((2ULL & vlSelf->__VactTriggered.word(0U))) {
        vlSelf->__VtrigSched_h461d610d__0.resume("@(negedge tb_matrix.clk)");
    }
    if ((4ULL & vlSelf->__VactTriggered.word(0U))) {
        vlSelf->__VtrigSched_h6bd4ce0f__0.resume("@([changed] (3'h4 == tb_matrix.dut.tstate))");
    }
    if ((8ULL & vlSelf->__VactTriggered.word(0U))) {
        vlSelf->__VtrigSched_h130f1dcd__0.resume("@([changed] (3'h4 == tb_matrix.dut.rstate))");
    }
    if ((0x10ULL & vlSelf->__VactTriggered.word(0U))) {
        vlSelf->__VdlySched.resume();
    }
}

void Vtb_matrix___024root___timing_commit(Vtb_matrix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root___timing_commit\n"); );
    // Body
    if ((! (2ULL & vlSelf->__VactTriggered.word(0U)))) {
        vlSelf->__VtrigSched_h461d610d__0.commit("@(negedge tb_matrix.clk)");
    }
    if ((! (4ULL & vlSelf->__VactTriggered.word(0U)))) {
        vlSelf->__VtrigSched_h6bd4ce0f__0.commit("@([changed] (3'h4 == tb_matrix.dut.tstate))");
    }
    if ((! (8ULL & vlSelf->__VactTriggered.word(0U)))) {
        vlSelf->__VtrigSched_h130f1dcd__0.commit("@([changed] (3'h4 == tb_matrix.dut.rstate))");
    }
}

void Vtb_matrix___024root___eval_triggers__act(Vtb_matrix___024root* vlSelf);

bool Vtb_matrix___024root___eval_phase__act(Vtb_matrix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root___eval_phase__act\n"); );
    // Init
    VlTriggerVec<5> __VpreTriggered;
    CData/*0:0*/ __VactExecute;
    // Body
    Vtb_matrix___024root___eval_triggers__act(vlSelf);
    Vtb_matrix___024root___timing_commit(vlSelf);
    __VactExecute = vlSelf->__VactTriggered.any();
    if (__VactExecute) {
        __VpreTriggered.andNot(vlSelf->__VactTriggered, vlSelf->__VnbaTriggered);
        vlSelf->__VnbaTriggered.thisOr(vlSelf->__VactTriggered);
        Vtb_matrix___024root___timing_resume(vlSelf);
        Vtb_matrix___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

bool Vtb_matrix___024root___eval_phase__nba(Vtb_matrix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root___eval_phase__nba\n"); );
    // Init
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = vlSelf->__VnbaTriggered.any();
    if (__VnbaExecute) {
        Vtb_matrix___024root___eval_nba(vlSelf);
        vlSelf->__VnbaTriggered.clear();
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_matrix___024root___dump_triggers__nba(Vtb_matrix___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_matrix___024root___dump_triggers__act(Vtb_matrix___024root* vlSelf);
#endif  // VL_DEBUG

void Vtb_matrix___024root___eval(Vtb_matrix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root___eval\n"); );
    // Init
    IData/*31:0*/ __VnbaIterCount;
    CData/*0:0*/ __VnbaContinue;
    // Body
    __VnbaIterCount = 0U;
    __VnbaContinue = 1U;
    while (__VnbaContinue) {
        if (VL_UNLIKELY((0x64U < __VnbaIterCount))) {
#ifdef VL_DEBUG
            Vtb_matrix___024root___dump_triggers__nba(vlSelf);
#endif
            VL_FATAL_MT("/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_matrix.v", 2, "", "NBA region did not converge.");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        __VnbaContinue = 0U;
        vlSelf->__VactIterCount = 0U;
        vlSelf->__VactContinue = 1U;
        while (vlSelf->__VactContinue) {
            if (VL_UNLIKELY((0x64U < vlSelf->__VactIterCount))) {
#ifdef VL_DEBUG
                Vtb_matrix___024root___dump_triggers__act(vlSelf);
#endif
                VL_FATAL_MT("/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_matrix.v", 2, "", "Active region did not converge.");
            }
            vlSelf->__VactIterCount = ((IData)(1U) 
                                       + vlSelf->__VactIterCount);
            vlSelf->__VactContinue = 0U;
            if (Vtb_matrix___024root___eval_phase__act(vlSelf)) {
                vlSelf->__VactContinue = 1U;
            }
        }
        if (Vtb_matrix___024root___eval_phase__nba(vlSelf)) {
            __VnbaContinue = 1U;
        }
    }
}

#ifdef VL_DEBUG
void Vtb_matrix___024root___eval_debug_assertions(Vtb_matrix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root___eval_debug_assertions\n"); );
}
#endif  // VL_DEBUG
