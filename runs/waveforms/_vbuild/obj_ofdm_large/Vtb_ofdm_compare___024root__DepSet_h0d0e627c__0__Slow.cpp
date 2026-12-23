// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_ofdm_compare.h for the primary calling header

#include "Vtb_ofdm_compare__pch.h"
#include "Vtb_ofdm_compare___024root.h"

VL_ATTR_COLD void Vtb_ofdm_compare___024root___eval_static__TOP(Vtb_ofdm_compare___024root* vlSelf);

VL_ATTR_COLD void Vtb_ofdm_compare___024root___eval_static(Vtb_ofdm_compare___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root___eval_static\n"); );
    // Body
    Vtb_ofdm_compare___024root___eval_static__TOP(vlSelf);
    vlSelf->__Vm_traceActivity[3U] = 1U;
    vlSelf->__Vm_traceActivity[2U] = 1U;
    vlSelf->__Vm_traceActivity[1U] = 1U;
    vlSelf->__Vm_traceActivity[0U] = 1U;
}

VL_ATTR_COLD void Vtb_ofdm_compare___024root___eval_static__TOP(Vtb_ofdm_compare___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root___eval_static__TOP\n"); );
    // Body
    vlSelf->tb_ofdm_compare__DOT__clk = 0U;
    vlSelf->tb_ofdm_compare__DOT__rst = 1U;
    vlSelf->tb_ofdm_compare__DOT__tx_start = 0U;
    vlSelf->tb_ofdm_compare__DOT__rx_start = 0U;
    vlSelf->tb_ofdm_compare__DOT__rx_we = 0U;
    vlSelf->tb_ofdm_compare__DOT__csi_we = 0U;
}

VL_ATTR_COLD void Vtb_ofdm_compare___024root___eval_final(Vtb_ofdm_compare___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root___eval_final\n"); );
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_ofdm_compare___024root___dump_triggers__stl(Vtb_ofdm_compare___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vtb_ofdm_compare___024root___eval_phase__stl(Vtb_ofdm_compare___024root* vlSelf);

VL_ATTR_COLD void Vtb_ofdm_compare___024root___eval_settle(Vtb_ofdm_compare___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root___eval_settle\n"); );
    // Init
    IData/*31:0*/ __VstlIterCount;
    CData/*0:0*/ __VstlContinue;
    // Body
    __VstlIterCount = 0U;
    vlSelf->__VstlFirstIteration = 1U;
    __VstlContinue = 1U;
    while (__VstlContinue) {
        if (VL_UNLIKELY((0x64U < __VstlIterCount))) {
#ifdef VL_DEBUG
            Vtb_ofdm_compare___024root___dump_triggers__stl(vlSelf);
#endif
            VL_FATAL_MT("/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_ofdm_compare.v", 2, "", "Settle region did not converge.");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        __VstlContinue = 0U;
        if (Vtb_ofdm_compare___024root___eval_phase__stl(vlSelf)) {
            __VstlContinue = 1U;
        }
        vlSelf->__VstlFirstIteration = 0U;
    }
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_ofdm_compare___024root___dump_triggers__stl(Vtb_ofdm_compare___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VstlTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VstlTriggered.word(0U))) {
        VL_DBG_MSGF("         'stl' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_ofdm_compare___024root___stl_sequent__TOP__0(Vtb_ofdm_compare___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root___stl_sequent__TOP__0\n"); );
    // Init
    IData/*31:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__step__0__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__step__0__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__step__0__x;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__step__0__x = 0;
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
    IData/*16:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__fold__15__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__fold__15__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__fold__15__ph;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__fold__15__ph = 0;
    IData/*16:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__fold__16__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__fold__16__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__fold__16__ph;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__fold__16__ph = 0;
    IData/*16:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__21__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__21__Vfuncout = 0;
    IData/*23:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__21__x;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__21__x = 0;
    IData/*16:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__22__Vfuncout;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__22__Vfuncout = 0;
    IData/*23:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__22__x;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__22__x = 0;
    // Body
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__last_word 
        = (0x7fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__last_bfly 
        = (0x3fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__last_j 
        = (0x8fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT____VdfgTmp_h833f2c5f__0 
        = ((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate)) 
           & (4U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state)));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__ref_bit_ram__a_we 
        = ((~ (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__done)) 
           & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__busy));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__ph_dopp 
        = VL_MULS_III(32, ((vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_rdata[1U] 
                            << 0x10U) | (vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_rdata[0U] 
                                         >> 0x10U)), 
                      (0xffffU & ((IData)(0x50U) + 
                                  ((IData)(0x90U) * (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__col)))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__ph_del 
        = VL_SHIFTL_III(32,32,32, ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__row) 
                                   * (0xffffU & vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_rdata[0U])), 0x19U);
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
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__cv 
        = (0x1ffffU & (vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__cb 
                       - (0x1ffffU & (((IData)(0x800U) 
                                       + vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__cp) 
                                      >> 0xcU))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__sv 
        = (0x1ffffU & (vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__sb 
                       - (0x1ffffU & (((IData)(0x800U) 
                                       + vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__sp) 
                                      >> 0xcU))));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__fill_done 
        = ((1U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tstate)) 
           & ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__map_valid) 
              & (0xfffU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__map_index))));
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
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__diff 
        = ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__ref_rdata) 
           ^ (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__got));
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
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__step__0__x 
        = vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__s;
    __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__step__0__Vfuncout 
        = (VL_SHIFTR_III(32,32,32, __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__step__0__x, 1U) 
           ^ ((1U & __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__step__0__x)
               ? 0x80200003U : 0U));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__s1 
        = __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__step__0__Vfuncout;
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
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__pos 
        = ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt) 
           & (((IData)(1U) << (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__stage)) 
              - (IData)(1U)));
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
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__wrong 
        = (3U & ((1U & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__diff)) 
                 + VL_SHIFTR_III(2,2,32, (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__diff), 1U)));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__prbs_data 
        = ((2U & (vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__s1 
                  << 1U)) | (1U & vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__s));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__widx 
        = ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__f_ssof)
            ? 0U : (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__go_tx = 
        ((IData)(vlSelf->tb_ofdm_compare__DOT__tx_start) 
         & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__idle));
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__go_rx = 
        ((IData)(vlSelf->tb_ofdm_compare__DOT__rx_start) 
         & ((~ (IData)(vlSelf->tb_ofdm_compare__DOT__tx_start)) 
            & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__idle)));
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
}

VL_ATTR_COLD void Vtb_ofdm_compare___024root___eval_stl(Vtb_ofdm_compare___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root___eval_stl\n"); );
    // Body
    if ((1ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vtb_ofdm_compare___024root___stl_sequent__TOP__0(vlSelf);
        vlSelf->__Vm_traceActivity[3U] = 1U;
        vlSelf->__Vm_traceActivity[2U] = 1U;
        vlSelf->__Vm_traceActivity[1U] = 1U;
        vlSelf->__Vm_traceActivity[0U] = 1U;
    }
}

VL_ATTR_COLD void Vtb_ofdm_compare___024root___eval_triggers__stl(Vtb_ofdm_compare___024root* vlSelf);

VL_ATTR_COLD bool Vtb_ofdm_compare___024root___eval_phase__stl(Vtb_ofdm_compare___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root___eval_phase__stl\n"); );
    // Init
    CData/*0:0*/ __VstlExecute;
    // Body
    Vtb_ofdm_compare___024root___eval_triggers__stl(vlSelf);
    __VstlExecute = vlSelf->__VstlTriggered.any();
    if (__VstlExecute) {
        Vtb_ofdm_compare___024root___eval_stl(vlSelf);
    }
    return (__VstlExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_ofdm_compare___024root___dump_triggers__act(Vtb_ofdm_compare___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VactTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 0 is active: @(posedge tb_ofdm_compare.clk)\n");
    }
    if ((2ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 1 is active: @(negedge tb_ofdm_compare.clk)\n");
    }
    if ((4ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 2 is active: @([changed] (3'h4 == tb_ofdm_compare.dut.tstate))\n");
    }
    if ((8ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 3 is active: @([changed] (3'h5 == tb_ofdm_compare.dut.rstate))\n");
    }
    if ((0x10ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 4 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_ofdm_compare___024root___dump_triggers__nba(Vtb_ofdm_compare___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root___dump_triggers__nba\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VnbaTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 0 is active: @(posedge tb_ofdm_compare.clk)\n");
    }
    if ((2ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 1 is active: @(negedge tb_ofdm_compare.clk)\n");
    }
    if ((4ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 2 is active: @([changed] (3'h4 == tb_ofdm_compare.dut.tstate))\n");
    }
    if ((8ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 3 is active: @([changed] (3'h5 == tb_ofdm_compare.dut.rstate))\n");
    }
    if ((0x10ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 4 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_ofdm_compare___024root___ctor_var_reset(Vtb_ofdm_compare___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root___ctor_var_reset\n"); );
    // Body
    vlSelf->tb_ofdm_compare__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->tb_ofdm_compare__DOT__rst = VL_RAND_RESET_I(1);
    vlSelf->tb_ofdm_compare__DOT__tx_start = VL_RAND_RESET_I(1);
    vlSelf->tb_ofdm_compare__DOT__rx_start = VL_RAND_RESET_I(1);
    vlSelf->tb_ofdm_compare__DOT__rx_we = VL_RAND_RESET_I(1);
    vlSelf->tb_ofdm_compare__DOT__csi_we = VL_RAND_RESET_I(1);
    vlSelf->tb_ofdm_compare__DOT__tx_addr = VL_RAND_RESET_I(13);
    vlSelf->tb_ofdm_compare__DOT__rx_addr = VL_RAND_RESET_I(13);
    vlSelf->tb_ofdm_compare__DOT__idx = VL_RAND_RESET_I(2);
    for (int __Vi0 = 0; __Vi0 < 4640; ++__Vi0) {
        vlSelf->tb_ofdm_compare__DOT__samples[__Vi0] = VL_RAND_RESET_I(32);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        VL_RAND_RESET_W(80, vlSelf->tb_ofdm_compare__DOT__taps[__Vi0]);
    }
    VL_RAND_RESET_W(2048, vlSelf->tb_ofdm_compare__DOT__txout_file);
    VL_RAND_RESET_W(2048, vlSelf->tb_ofdm_compare__DOT__rxfile);
    VL_RAND_RESET_W(2048, vlSelf->tb_ofdm_compare__DOT__tapfile);
    VL_RAND_RESET_W(2048, vlSelf->tb_ofdm_compare__DOT__vcdfile);
    vlSelf->tb_ofdm_compare__DOT__mode = VL_RAND_RESET_I(32);
    vlSelf->tb_ofdm_compare__DOT__count = VL_RAND_RESET_I(32);
    vlSelf->tb_ofdm_compare__DOT__offset = VL_RAND_RESET_I(32);
    vlSelf->tb_ofdm_compare__DOT__i = VL_RAND_RESET_I(32);
    vlSelf->tb_ofdm_compare__DOT__seed = VL_RAND_RESET_I(32);
    vlSelf->tb_ofdm_compare__DOT__fd = 0;
    vlSelf->tb_ofdm_compare__DOT__phase = VL_RAND_RESET_I(32);
    vlSelf->tb_ofdm_compare__DOT__tx_len = VL_RAND_RESET_I(16);
    vlSelf->tb_ofdm_compare__DOT__txr_rdata = VL_RAND_RESET_I(32);
    vlSelf->tb_ofdm_compare__DOT__tx_cyc = VL_RAND_RESET_I(32);
    vlSelf->tb_ofdm_compare__DOT__rx_cyc = VL_RAND_RESET_I(32);
    vlSelf->tb_ofdm_compare__DOT__clip_tx = VL_RAND_RESET_I(32);
    vlSelf->tb_ofdm_compare__DOT__clip_rx = VL_RAND_RESET_I(32);
    VL_RAND_RESET_W(80, vlSelf->tb_ofdm_compare__DOT____Vcellinp__dut__csi_wdata);
    vlSelf->tb_ofdm_compare__DOT____Vcellinp__dut__rxw_wdata = VL_RAND_RESET_I(32);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__tstate = VL_RAND_RESET_I(3);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate = VL_RAND_RESET_I(3);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__idle = VL_RAND_RESET_I(1);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__go_tx = VL_RAND_RESET_I(1);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__go_rx = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(80, vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_rdata);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__map_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__prbs_data = VL_RAND_RESET_I(2);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__ref_rdata = VL_RAND_RESET_I(2);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__map_index = VL_RAND_RESET_I(12);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__map_data = VL_RAND_RESET_Q(48);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__ref_bit_ram__a_we = VL_RAND_RESET_I(1);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__fill_done = VL_RAND_RESET_I(1);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__rx_rdata = VL_RAND_RESET_I(32);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__grid_a = VL_RAND_RESET_Q(48);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__grid_b = VL_RAND_RESET_Q(48);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__t_sv = VL_RAND_RESET_I(1);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__r_sv = VL_RAND_RESET_I(1);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__f_ssof = VL_RAND_RESET_I(1);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__fft_sat = VL_RAND_RESET_I(1);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__eq_we = VL_RAND_RESET_I(1);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__eq_waddr = VL_RAND_RESET_I(12);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__eq_wdata = VL_RAND_RESET_Q(48);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__grid_ram__a_wdata = VL_RAND_RESET_Q(48);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__grid_ram__a_addr = VL_RAND_RESET_I(12);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__grid_ram__a_we = VL_RAND_RESET_I(1);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__q_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__q_eof = VL_RAND_RESET_I(1);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__q_clip = VL_RAND_RESET_I(1);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__q_data = VL_RAND_RESET_I(32);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT____VdfgTmp_h833f2c5f__0 = 0;
    VL_RAND_RESET_W(80, vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__a_rdata);
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        VL_RAND_RESET_W(80, vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem[__Vi0]);
    }
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__busy = VL_RAND_RESET_I(1);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__done = VL_RAND_RESET_I(1);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__s = VL_RAND_RESET_I(32);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__idx = VL_RAND_RESET_I(12);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__s1 = VL_RAND_RESET_I(32);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__ref_bit_ram__DOT__a_rdata = VL_RAND_RESET_I(2);
    for (int __Vi0 = 0; __Vi0 < 4096; ++__Vi0) {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__ref_bit_ram__DOT__mem[__Vi0] = VL_RAND_RESET_I(2);
    }
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__rx_ram__DOT__a_rdata = VL_RAND_RESET_I(32);
    for (int __Vi0 = 0; __Vi0 < 4640; ++__Vi0) {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__rx_ram__DOT__mem[__Vi0] = VL_RAND_RESET_I(32);
    }
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__rx_ram__DOT____Vlvbound_hdfb64e05__0 = VL_RAND_RESET_I(32);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state = VL_RAND_RESET_I(2);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__m = VL_RAND_RESET_I(7);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__n = VL_RAND_RESET_I(5);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__ptr = VL_RAND_RESET_I(16);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state = VL_RAND_RESET_I(3);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row = VL_RAND_RESET_I(7);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__col = VL_RAND_RESET_I(5);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state = VL_RAND_RESET_I(3);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row = VL_RAND_RESET_I(7);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__col = VL_RAND_RESET_I(5);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state = VL_RAND_RESET_I(3);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt = VL_RAND_RESET_I(7);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__stage = VL_RAND_RESET_I(4);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__scaling = VL_RAND_RESET_I(1);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__inv = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 128; ++__Vi0) {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem[__Vi0] = VL_RAND_RESET_Q(48);
    }
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bitrev__Vstatic__i = VL_RAND_RESET_I(32);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q = VL_RAND_RESET_Q(48);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__half = VL_RAND_RESET_I(1);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__rest = VL_RAND_RESET_I(1);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__pos = VL_RAND_RESET_I(7);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ia = VL_RAND_RESET_I(7);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ib = VL_RAND_RESET_I(7);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__k = VL_RAND_RESET_I(6);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cos_k = VL_RAND_RESET_I(18);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__sin_k = VL_RAND_RESET_I(18);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ar = VL_RAND_RESET_I(24);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ai = VL_RAND_RESET_I(24);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__br = VL_RAND_RESET_I(24);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bi = VL_RAND_RESET_I(24);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__wr = VL_RAND_RESET_I(18);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__wi = VL_RAND_RESET_I(18);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__p_rr = VL_RAND_RESET_Q(42);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__p_ii = VL_RAND_RESET_Q(42);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__p_ri = VL_RAND_RESET_Q(42);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__p_ir = VL_RAND_RESET_Q(42);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__tr = VL_RAND_RESET_I(25);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ti = VL_RAND_RESET_I(25);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__xr = VL_RAND_RESET_I(25);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__xi = VL_RAND_RESET_I(25);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__yr = VL_RAND_RESET_I(25);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__yi = VL_RAND_RESET_I(25);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__last_word = VL_RAND_RESET_I(1);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__last_bfly = VL_RAND_RESET_I(1);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__widx = VL_RAND_RESET_I(7);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT____Vlvbound_hc696a0b9__0 = VL_RAND_RESET_I(1);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state = VL_RAND_RESET_I(3);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__row = VL_RAND_RESET_I(7);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__col = VL_RAND_RESET_I(5);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__tp = VL_RAND_RESET_I(2);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_en = VL_RAND_RESET_I(1);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_ph = VL_RAND_RESET_I(32);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__yr = VL_RAND_RESET_I(24);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__yi = VL_RAND_RESET_I(24);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__gi = VL_RAND_RESET_I(16);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__gq = VL_RAND_RESET_I(16);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hr = VL_RAND_RESET_I(24);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hi = VL_RAND_RESET_I(24);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_cos = VL_RAND_RESET_I(18);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_sin = VL_RAND_RESET_I(18);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__ph_dopp = VL_RAND_RESET_I(32);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__ph_del = VL_RAND_RESET_I(32);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__h_re_p = VL_RAND_RESET_Q(36);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__h_im_p = VL_RAND_RESET_Q(36);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__x_re_p = VL_RAND_RESET_Q(48);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__x_im_p = VL_RAND_RESET_Q(48);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__sat24__Vstatic__s = VL_RAND_RESET_Q(48);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__v = VL_RAND_RESET_I(4);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__ph = VL_RAND_RESET_I(32);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__rc = VL_RAND_RESET_I(17);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__rs = VL_RAND_RESET_I(17);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__c0 = VL_RAND_RESET_I(17);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__c1 = VL_RAND_RESET_I(17);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__s0 = VL_RAND_RESET_I(17);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__s1 = VL_RAND_RESET_I(17);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__cf = VL_RAND_RESET_I(12);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__sf = VL_RAND_RESET_I(12);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__cn = VL_RAND_RESET_I(2);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__sn = VL_RAND_RESET_I(2);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__cb = VL_RAND_RESET_I(17);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__sb = VL_RAND_RESET_I(17);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__cp = VL_RAND_RESET_I(29);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__sp = VL_RAND_RESET_I(29);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__cv = VL_RAND_RESET_I(17);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__sv = VL_RAND_RESET_I(17);
    for (int __Vi0 = 0; __Vi0 < 4096; ++__Vi0) {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__grid_ram__DOT__mem[__Vi0] = VL_RAND_RESET_Q(48);
    }
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state = VL_RAND_RESET_I(2);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__n = VL_RAND_RESET_I(5);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j = VL_RAND_RESET_I(8);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__last_j = VL_RAND_RESET_I(1);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__m_sof = VL_RAND_RESET_I(1);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__Vstatic__r = VL_RAND_RESET_I(21);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__i = VL_RAND_RESET_I(17);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q = VL_RAND_RESET_I(17);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__tx_ram__DOT__a_rdata = VL_RAND_RESET_I(32);
    for (int __Vi0 = 0; __Vi0 < 4608; ++__Vi0) {
        vlSelf->tb_ofdm_compare__DOT__dut__DOT__tx_ram__DOT__mem[__Vi0] = VL_RAND_RESET_I(32);
    }
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__tx_ram__DOT____Vlvbound_hf6a64b4b__0 = VL_RAND_RESET_I(32);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__state = VL_RAND_RESET_I(2);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__idx = VL_RAND_RESET_I(12);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__pending = VL_RAND_RESET_I(1);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__got = VL_RAND_RESET_I(2);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__bits = VL_RAND_RESET_I(32);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__errors = VL_RAND_RESET_I(32);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__diff = VL_RAND_RESET_I(2);
    vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__wrong = VL_RAND_RESET_I(2);
    vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__Vfuncout = VL_RAND_RESET_I(18);
    vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k = VL_RAND_RESET_I(6);
    vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__Vfuncout = VL_RAND_RESET_I(18);
    vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k = VL_RAND_RESET_I(6);
    vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__Vfuncout = VL_RAND_RESET_I(18);
    vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k = VL_RAND_RESET_I(6);
    vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__Vfuncout = VL_RAND_RESET_I(18);
    vlSelf->__Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k = VL_RAND_RESET_I(6);
    vlSelf->__Vtrigprevexpr___TOP__tb_ofdm_compare__DOT__clk__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr_hf812c94f__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr_h46465c49__0 = VL_RAND_RESET_I(1);
    vlSelf->__VactDidInit = 0;
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->__Vm_traceActivity[__Vi0] = 0;
    }
}
