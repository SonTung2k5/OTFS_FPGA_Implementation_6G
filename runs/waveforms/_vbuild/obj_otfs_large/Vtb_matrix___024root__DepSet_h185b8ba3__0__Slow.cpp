// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_matrix.h for the primary calling header

#include "Vtb_matrix__pch.h"
#include "Vtb_matrix___024root.h"

VL_ATTR_COLD void Vtb_matrix___024root___eval_static__TOP(Vtb_matrix___024root* vlSelf);

VL_ATTR_COLD void Vtb_matrix___024root___eval_static(Vtb_matrix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root___eval_static\n"); );
    // Body
    Vtb_matrix___024root___eval_static__TOP(vlSelf);
    vlSelf->__Vm_traceActivity[5U] = 1U;
    vlSelf->__Vm_traceActivity[4U] = 1U;
    vlSelf->__Vm_traceActivity[3U] = 1U;
    vlSelf->__Vm_traceActivity[2U] = 1U;
    vlSelf->__Vm_traceActivity[1U] = 1U;
    vlSelf->__Vm_traceActivity[0U] = 1U;
}

VL_ATTR_COLD void Vtb_matrix___024root___eval_static__TOP(Vtb_matrix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root___eval_static__TOP\n"); );
    // Body
    vlSelf->tb_matrix__DOT__clk = 0U;
    vlSelf->tb_matrix__DOT__rst = 1U;
    vlSelf->tb_matrix__DOT__tx_start = 0U;
    vlSelf->tb_matrix__DOT__rx_start = 0U;
    vlSelf->tb_matrix__DOT__rx_we = 0U;
    vlSelf->tb_matrix__DOT__csi_we = 0U;
}

VL_ATTR_COLD void Vtb_matrix___024root___eval_final(Vtb_matrix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root___eval_final\n"); );
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_matrix___024root___dump_triggers__stl(Vtb_matrix___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vtb_matrix___024root___eval_phase__stl(Vtb_matrix___024root* vlSelf);

VL_ATTR_COLD void Vtb_matrix___024root___eval_settle(Vtb_matrix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root___eval_settle\n"); );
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
            Vtb_matrix___024root___dump_triggers__stl(vlSelf);
#endif
            VL_FATAL_MT("/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/ofdm_rtl/tb_matrix.v", 2, "", "Settle region did not converge.");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        __VstlContinue = 0U;
        if (Vtb_matrix___024root___eval_phase__stl(vlSelf)) {
            __VstlContinue = 1U;
        }
        vlSelf->__VstlFirstIteration = 0U;
    }
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_matrix___024root___dump_triggers__stl(Vtb_matrix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VstlTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VstlTriggered.word(0U))) {
        VL_DBG_MSGF("         'stl' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_matrix___024root___stl_sequent__TOP__0(Vtb_matrix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root___stl_sequent__TOP__0\n"); );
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
    IData/*16:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__36__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__36__Vfuncout = 0;
    IData/*23:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__36__x;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__36__x = 0;
    IData/*16:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__37__Vfuncout;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__37__Vfuncout = 0;
    IData/*23:0*/ __Vfunc_tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__37__x;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__37__x = 0;
    // Body
    vlSelf->tb_matrix__DOT__dut__DOT__solving = (5U 
                                                 == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate));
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
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__last_word 
        = (0x1fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt));
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__last_bfly 
        = (0xfU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__last_j 
        = (0x8fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__j));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gq 
        = (0x1fffffffffffULL & ((vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_im 
                                 >> 0x13U) + (QData)((IData)(
                                                             ((vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_im 
                                                               >> 0x12U) 
                                                              & (0ULL 
                                                                 != 
                                                                 (0xbffffULL 
                                                                  & vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_im)))))));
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
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__y0 
        = (((QData)((IData)((3U & (- (IData)((1U & (IData)(
                                                           (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_im 
                                                            >> 0x24U)))))))) 
            << 0x39U) | (0x1fffffffff00000ULL & (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_im 
                                                 << 0x14U)));
    vlSelf->tb_matrix__DOT__dut__DOT__tap_we = ((IData)(vlSelf->tb_matrix__DOT__csi_we) 
                                                | (6U 
                                                   == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state)));
    vlSelf->tb_matrix__DOT__dut__DOT____VdfgTmp_h1b1d9674__0 
        = ((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate)) 
           & (3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__state)));
    vlSelf->tb_matrix__DOT__dut__DOT____VdfgTmp_h3de7db6f__0 
        = ((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tstate)) 
           & (4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state)));
    vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__ref_bit_ram__a_we 
        = ((~ (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__done)) 
           & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__busy));
    vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__tx_ram__a_we 
        = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__q_valid) 
           | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tr_valid));
    vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__busy 
        = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__fs_done) 
           | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__run));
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
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__last_tap 
        = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__p) 
           == (7U & ((IData)(vlSelf->tb_matrix__DOT__tap_count) 
                     - (IData)(1U))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_train__DOT__busy 
        = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__tr_done) 
           | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tr_valid));
    vlSelf->tb_matrix__DOT____Vcellinp__dut__rxw_wdata 
        = ((0x221fU >= (IData)(vlSelf->tb_matrix__DOT__addr))
            ? vlSelf->tb_matrix__DOT__samples[vlSelf->tb_matrix__DOT__addr]
            : 0U);
    vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__hit 
        = (((vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__acc 
             << 4U) > vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__thr) 
           & (0x100ULL < vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__acc));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__hit 
        = ((0x7fffffffff0ULL & (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_re 
                                << 4U)) > vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__thr);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__weak_c 
        = ((0x1fffffffffc0000ULL & (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__u 
                                    >> 2U)) < (0x1ffffffffffffffULL 
                                               & (0x62ceULL 
                                                  * vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__thr)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__vs 
        = (0x7ffffffffffffffULL & VL_SHIFTRS_QQI(59,59,5, vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__v, (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__i)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__us 
        = (0x7ffffffffffffffULL & VL_SHIFTRS_QQI(59,59,5, vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__u, (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__i)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__busy 
        = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__ang_done) 
           | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__run));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__cv 
        = (0x1ffffU & (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__cb 
                       - (0x1ffffU & (((IData)(0x800U) 
                                       + vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__cp) 
                                      >> 0xcU))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__sv 
        = (0x1ffffU & (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__sb 
                       - (0x1ffffU & (((IData)(0x800U) 
                                       + vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__sp) 
                                      >> 0xcU))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__cv 
        = (0x1ffffU & (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__cb 
                       - (0x1ffffU & (((IData)(0x800U) 
                                       + vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__cp) 
                                      >> 0xcU))));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__sv 
        = (0x1ffffU & (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__sb 
                       - (0x1ffffU & (((IData)(0x800U) 
                                       + vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__sp) 
                                      >> 0xcU))));
    vlSelf->tb_matrix__DOT__dut__DOT__fill_done = (
                                                   (1U 
                                                    == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tstate)) 
                                                   & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__map_valid) 
                                                      & (0xfffU 
                                                         == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__map_index))));
    vlSelf->tb_matrix__DOT__dut__DOT__synced = ((6U 
                                                 == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate)) 
                                                & ((~ (IData)(vlSelf->tb_matrix__DOT__dut__DOT__fs_fail)) 
                                                   & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__fs_done)));
    vlSelf->tb_matrix__DOT__dut__DOT__measured = ((7U 
                                                   == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate)) 
                                                  & ((~ (IData)(vlSelf->tb_matrix__DOT__dut__DOT__est_fail)) 
                                                     & (7U 
                                                        == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state))));
    vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__tx_ram__a_wdata 
        = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__tr_valid)
            ? (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__tr_valid) 
                & (0U == (0xffU & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_train__DOT__t))))
                ? 0x2000U : 0U) : vlSelf->tb_matrix__DOT__dut__DOT__q_data);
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
    vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__diff 
        = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__ref_rdata) 
           ^ (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__got));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__lo_a 
        = ((vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_e
            [1U] <= vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_e
            [0U]) ? 1U : 0U);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__lo_b 
        = ((vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_e
            [3U] <= vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_e
            [2U]) ? 3U : 2U);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__next 
        = ((vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__rem 
            << 1U) | (QData)((IData)((1U & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__low) 
                                            >> 0xfU)))));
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
    __Vfunc_tb_matrix__DOT__dut__DOT__u_prbs__DOT__step__0__x 
        = vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__s;
    __Vfunc_tb_matrix__DOT__dut__DOT__u_prbs__DOT__step__0__Vfuncout 
        = (VL_SHIFTR_III(32,32,32, __Vfunc_tb_matrix__DOT__dut__DOT__u_prbs__DOT__step__0__x, 1U) 
           ^ ((1U & __Vfunc_tb_matrix__DOT__dut__DOT__u_prbs__DOT__step__0__x)
               ? 0x80200003U : 0U));
    vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__s1 
        = __Vfunc_tb_matrix__DOT__dut__DOT__u_prbs__DOT__step__0__Vfuncout;
    vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__issue 
        = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__run) 
           & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__cnt) 
              != ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__noise)
                   ? 0x200U : 0x10U)));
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
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_waddr 
        = ((0xfe0U & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__out) 
                      << 5U)) | (0x1fU & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__out) 
                                          >> 7U)));
    if ((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__r_ram__a_we 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_we;
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__r_ram__a_wdata 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_wdata;
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_chan__x_rdata 
            = vlSelf->tb_matrix__DOT__dut__DOT__grid_b;
    } else {
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__r_ram__a_we 
            = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z_we) 
               & (9U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state)));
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
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__q_ram__a_wdata 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_wdata;
    } else {
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__q_ram__a_we 
            = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z_we) 
               & (6U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state)));
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__q_ram__a_wdata 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z;
    }
    if ((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tstate))) {
        vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__grid_ram__a_wdata 
            = vlSelf->tb_matrix__DOT__dut__DOT__map_data;
        vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__grid_ram__a_addr 
            = vlSelf->tb_matrix__DOT__dut__DOT__map_index;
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
        vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__grid_ram__a_addr 
            = (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__m) 
                << 5U) | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__n));
    } else if ((5U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))) {
        vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__grid_ram__a_wdata 
            = ((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))
                ? 0ULL : vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z);
        vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__grid_ram__a_addr 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__o;
    } else {
        vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__grid_ram__a_wdata 
            = vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem
            [vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt];
        vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__grid_ram__a_addr 
            = ((0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))
                ? (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__row) 
                    << 5U) | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__col))
                : (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__row) 
                    << 5U) | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__col)));
    }
    vlSelf->tb_matrix__DOT__dut__DOT__tap_waddr = (
                                                   (6U 
                                                    == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state))
                                                    ? (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__tap)
                                                    : (IData)(vlSelf->tb_matrix__DOT__idx));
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
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__q_ram__a_addr 
        = ((5U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))
            ? (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_waddr)
            : (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__o));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__r_ram__a_addr 
        = ((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))
            ? (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_waddr)
            : (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__o));
    vlSelf->tb_matrix__DOT__dut__DOT__t_sv = ((0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate)) 
                                              & (4U 
                                                 == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__state)));
    vlSelf->tb_matrix__DOT__dut__DOT__r_sv = ((4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__state)) 
                                              & (0U 
                                                 != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate)));
    vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__grid_ram__a_we 
        = ((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tstate))
            ? (IData)(vlSelf->tb_matrix__DOT__dut__DOT__map_valid)
            : ((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))
                ? (2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__state))
                : ((5U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))
                    ? ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z_we) 
                       & ((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state)) 
                          | (8U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))))
                    : ((0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))
                        ? ((3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state)) 
                           & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__r_sv))
                        : ((3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state)) 
                           & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__t_sv))))));
    vlSelf->tb_matrix__DOT__dut__DOT__idle = ((0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tstate)) 
                                              & (0U 
                                                 == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate)));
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
    vlSelf->tb_matrix__DOT____Vcellinp__dut__csi_count 
        = ((1U == vlSelf->tb_matrix__DOT__mode) ? (7U 
                                                   & vlSelf->tb_matrix__DOT__count)
            : 0U);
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
    vlSelf->tb_matrix__DOT____Vcellinp__dut__rx_timing 
        = ((2U == vlSelf->tb_matrix__DOT__mode) ? 0xffffU
            : (0xffffU & vlSelf->tb_matrix__DOT__offset));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT____VdfgTmp_h354d62a4__0 
        = ((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state)) 
           | (2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__pos 
        = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt) 
           & (((IData)(1U) << (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__stage)) 
              - (IData)(1U)));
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
    vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__wrong 
        = (3U & ((1U & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__diff)) 
                 + VL_SHIFTR_III(2,2,32, (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__diff), 1U)));
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__weak 
        = ((vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_e
            [vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__lo_b] 
            <= vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_e
            [vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__lo_a])
            ? (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__lo_b)
            : (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__lo_a));
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__fits 
        = (vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__next 
           >= vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__d);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__bad 
        = VL_GTES_IQQ(64, VL_SHIFTRS_QQI(64,64,32, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_div__num, 0x10U), vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_div__den);
    vlSelf->tb_matrix__DOT__dut__DOT__prbs_data = (
                                                   (2U 
                                                    & (vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__s1 
                                                       << 1U)) 
                                                   | (1U 
                                                      & vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__s));
    vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__summed 
        = ((~ ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__issue) 
               | ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__v1) 
                  | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__v2)))) 
           & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__run));
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__widx 
        = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__f_ssof)
            ? 0U : (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt));
    vlSelf->tb_matrix__DOT__dut__DOT__go_tx = ((IData)(vlSelf->tb_matrix__DOT__tx_start) 
                                               & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__idle));
    vlSelf->tb_matrix__DOT__dut__DOT__go_rx = ((IData)(vlSelf->tb_matrix__DOT__rx_start) 
                                               & ((~ (IData)(vlSelf->tb_matrix__DOT__tx_start)) 
                                                  & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__idle)));
    vlSelf->tb_matrix__DOT__dut__DOT__rx_csi_bad = 
        (1U & ((1U == (3U & vlSelf->tb_matrix__DOT__mode))
                ? ((0U == (IData)(vlSelf->tb_matrix__DOT____Vcellinp__dut__csi_count)) 
                   | ((4U < (IData)(vlSelf->tb_matrix__DOT____Vcellinp__dut__csi_count)) 
                      | (0U != ((~ ((IData)(0xfU) << (IData)(vlSelf->tb_matrix__DOT____Vcellinp__dut__csi_count))) 
                                & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tap_bad)))))
                : ((2U == (3U & vlSelf->tb_matrix__DOT__mode))
                    ? (~ vlSelf->tb_matrix__DOT__train)
                    : (0U != (3U & vlSelf->tb_matrix__DOT__mode)))));
    vlSelf->tb_matrix__DOT__dut__DOT__rx_sync_bad = 
        (1U & ((0xffffU == (IData)(vlSelf->tb_matrix__DOT____Vcellinp__dut__rx_timing))
                ? (~ vlSelf->tb_matrix__DOT__train)
                : (0x10U < (IData)(vlSelf->tb_matrix__DOT____Vcellinp__dut__rx_timing))));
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
    if ((6U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state))) {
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
        vlSelf->tb_matrix__DOT__dut__DOT__tap_wdata[0U] 
            = vlSelf->tb_matrix__DOT__taps[vlSelf->tb_matrix__DOT__idx][0U];
        vlSelf->tb_matrix__DOT__dut__DOT__tap_wdata[1U] 
            = vlSelf->tb_matrix__DOT__taps[vlSelf->tb_matrix__DOT__idx][1U];
        vlSelf->tb_matrix__DOT__dut__DOT__tap_wdata[2U] 
            = vlSelf->tb_matrix__DOT__taps[vlSelf->tb_matrix__DOT__idx][2U];
    }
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
    vlSelf->tb_matrix__DOT__dut__DOT__rx_bad = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__rx_sync_bad) 
                                                | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rx_csi_bad));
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
    vlSelf->tb_matrix__DOT__dut__DOT____VdfgTmp_h4ccaf9d3__0 
        = ((~ (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rx_bad)) 
           & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__go_rx));
    vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__u_sync__start 
        = ((IData)(vlSelf->tb_matrix__DOT__dut__DOT____VdfgTmp_h4ccaf9d3__0) 
           & (0xffffU == (IData)(vlSelf->tb_matrix__DOT____Vcellinp__dut__rx_timing)));
}

VL_ATTR_COLD void Vtb_matrix___024root___eval_stl(Vtb_matrix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root___eval_stl\n"); );
    // Body
    if ((1ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vtb_matrix___024root___stl_sequent__TOP__0(vlSelf);
        vlSelf->__Vm_traceActivity[5U] = 1U;
        vlSelf->__Vm_traceActivity[4U] = 1U;
        vlSelf->__Vm_traceActivity[3U] = 1U;
        vlSelf->__Vm_traceActivity[2U] = 1U;
        vlSelf->__Vm_traceActivity[1U] = 1U;
        vlSelf->__Vm_traceActivity[0U] = 1U;
    }
}

VL_ATTR_COLD void Vtb_matrix___024root___eval_triggers__stl(Vtb_matrix___024root* vlSelf);

VL_ATTR_COLD bool Vtb_matrix___024root___eval_phase__stl(Vtb_matrix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root___eval_phase__stl\n"); );
    // Init
    CData/*0:0*/ __VstlExecute;
    // Body
    Vtb_matrix___024root___eval_triggers__stl(vlSelf);
    __VstlExecute = vlSelf->__VstlTriggered.any();
    if (__VstlExecute) {
        Vtb_matrix___024root___eval_stl(vlSelf);
    }
    return (__VstlExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_matrix___024root___dump_triggers__act(Vtb_matrix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VactTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 0 is active: @(posedge tb_matrix.clk)\n");
    }
    if ((2ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 1 is active: @(negedge tb_matrix.clk)\n");
    }
    if ((4ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 2 is active: @([changed] (3'h4 == tb_matrix.dut.tstate))\n");
    }
    if ((8ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 3 is active: @([changed] (3'h4 == tb_matrix.dut.rstate))\n");
    }
    if ((0x10ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 4 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_matrix___024root___dump_triggers__nba(Vtb_matrix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root___dump_triggers__nba\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VnbaTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 0 is active: @(posedge tb_matrix.clk)\n");
    }
    if ((2ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 1 is active: @(negedge tb_matrix.clk)\n");
    }
    if ((4ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 2 is active: @([changed] (3'h4 == tb_matrix.dut.tstate))\n");
    }
    if ((8ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 3 is active: @([changed] (3'h4 == tb_matrix.dut.rstate))\n");
    }
    if ((0x10ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 4 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_matrix___024root___ctor_var_reset(Vtb_matrix___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root___ctor_var_reset\n"); );
    // Body
    vlSelf->tb_matrix__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__rst = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__tx_start = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__rx_start = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__rx_we = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__csi_we = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__addr = VL_RAND_RESET_I(14);
    vlSelf->tb_matrix__DOT__idx = VL_RAND_RESET_I(2);
    vlSelf->tb_matrix__DOT__raddr = VL_RAND_RESET_I(2);
    for (int __Vi0 = 0; __Vi0 < 8736; ++__Vi0) {
        vlSelf->tb_matrix__DOT__samples[__Vi0] = VL_RAND_RESET_I(32);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        VL_RAND_RESET_W(80, vlSelf->tb_matrix__DOT__taps[__Vi0]);
    }
    VL_RAND_RESET_W(2048, vlSelf->tb_matrix__DOT__rxfile);
    VL_RAND_RESET_W(2048, vlSelf->tb_matrix__DOT__tapfile);
    VL_RAND_RESET_W(2048, vlSelf->tb_matrix__DOT__vcdfile);
    vlSelf->tb_matrix__DOT__mode = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__train = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__count = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__offset = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__max_iters = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__i = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__seed = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__flags = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__tx_cyc = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__rx_cyc = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__clip_tx = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__clip_rx = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__iters = VL_RAND_RESET_I(8);
    vlSelf->tb_matrix__DOT__tap_count = VL_RAND_RESET_I(8);
    vlSelf->tb_matrix__DOT__sync_offset = VL_RAND_RESET_I(16);
    VL_RAND_RESET_W(80, vlSelf->tb_matrix__DOT__tap_rdata);
    vlSelf->tb_matrix__DOT____Vcellinp__dut__csi_count = VL_RAND_RESET_I(3);
    vlSelf->tb_matrix__DOT____Vcellinp__dut__rx_timing = VL_RAND_RESET_I(16);
    vlSelf->tb_matrix__DOT____Vcellinp__dut__rxw_wdata = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__dut__DOT__tx_len = VL_RAND_RESET_I(16);
    vlSelf->tb_matrix__DOT__dut__DOT__txr_rdata = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__dut__DOT__tstate = VL_RAND_RESET_I(3);
    vlSelf->tb_matrix__DOT__dut__DOT__rstate = VL_RAND_RESET_I(3);
    vlSelf->tb_matrix__DOT__dut__DOT__idle = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__go_tx = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__go_rx = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__rx_sync_bad = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__tx_tr = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__rx_tr = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__tap_bad = VL_RAND_RESET_I(4);
    vlSelf->tb_matrix__DOT__dut__DOT__rx_csi_bad = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__rx_bad = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__solving = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__tap_we = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__tap_waddr = VL_RAND_RESET_I(2);
    VL_RAND_RESET_W(80, vlSelf->tb_matrix__DOT__dut__DOT__tap_wdata);
    vlSelf->tb_matrix__DOT__dut__DOT__map_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__prbs_data = VL_RAND_RESET_I(2);
    vlSelf->tb_matrix__DOT__dut__DOT__ref_rdata = VL_RAND_RESET_I(2);
    vlSelf->tb_matrix__DOT__dut__DOT__map_index = VL_RAND_RESET_I(12);
    vlSelf->tb_matrix__DOT__dut__DOT__map_data = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__ref_bit_ram__a_we = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__fill_done = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__rx_raddr = VL_RAND_RESET_I(14);
    vlSelf->tb_matrix__DOT__dut__DOT__rx_rdata = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__dut__DOT__fs_done = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__fs_fail = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__fs_offset = VL_RAND_RESET_I(5);
    vlSelf->tb_matrix__DOT__dut__DOT__synced = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__est_fail = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__est_trunc = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__est_count = VL_RAND_RESET_I(3);
    vlSelf->tb_matrix__DOT__dut__DOT__est_start = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__measured = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__u_sync__start = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__cg_fail = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__grid_b = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT__cg_rounds = VL_RAND_RESET_I(8);
    vlSelf->tb_matrix__DOT__dut__DOT__grid_a = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT__t_sv = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__r_sv = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__f_ssof = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__fft_sat = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__grid_ram__a_wdata = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__grid_ram__a_addr = VL_RAND_RESET_I(12);
    vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__grid_ram__a_we = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__q_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__q_eof = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__q_clip = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__q_data = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__dut__DOT__tr_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__tr_done = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__tx_ram__a_wdata = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__tx_ram__a_we = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT____VdfgTmp_h4ccaf9d3__0 = 0;
    vlSelf->tb_matrix__DOT__dut__DOT____VdfgTmp_h1b1d9674__0 = 0;
    vlSelf->tb_matrix__DOT__dut__DOT____VdfgTmp_h3de7db6f__0 = 0;
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        VL_RAND_RESET_W(80, vlSelf->tb_matrix__DOT__dut__DOT__tap_ram__DOT__mem[__Vi0]);
    }
    vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__busy = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__done = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__s = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__idx = VL_RAND_RESET_I(12);
    vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__s1 = VL_RAND_RESET_I(32);
    for (int __Vi0 = 0; __Vi0 < 4096; ++__Vi0) {
        vlSelf->tb_matrix__DOT__dut__DOT__ref_bit_ram__DOT__mem[__Vi0] = VL_RAND_RESET_I(2);
    }
    vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__busy = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__run = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__noise = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__d = VL_RAND_RESET_I(5);
    vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__cnt = VL_RAND_RESET_I(10);
    vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__v1 = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__v2 = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__ii = VL_RAND_RESET_I(31);
    vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__qq = VL_RAND_RESET_I(31);
    vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__acc = VL_RAND_RESET_Q(41);
    vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__thr = VL_RAND_RESET_Q(43);
    vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__issue = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__summed = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__hit = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 8736; ++__Vi0) {
        vlSelf->tb_matrix__DOT__dut__DOT__rx_ram__DOT__mem[__Vi0] = VL_RAND_RESET_I(32);
    }
    vlSelf->tb_matrix__DOT__dut__DOT__rx_ram__DOT____Vlvbound_h2a968e02__0 = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state = VL_RAND_RESET_I(3);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__cnt = VL_RAND_RESET_I(10);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__scan = VL_RAND_RESET_I(5);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__tap = VL_RAND_RESET_I(2);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__thr = VL_RAND_RESET_Q(43);
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_d[__Vi0] = VL_RAND_RESET_I(5);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_e[__Vi0] = VL_RAND_RESET_Q(36);
    }
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__inc = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__issue = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__d = VL_RAND_RESET_I(5);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__v = VL_RAND_RESET_I(4);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__first = VL_RAND_RESET_I(4);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__last = VL_RAND_RESET_I(4);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__z2 = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__z3 = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__z4 = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__z5 = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__c = VL_RAND_RESET_I(18);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__s = VL_RAND_RESET_I(18);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_re = VL_RAND_RESET_Q(64);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_im = VL_RAND_RESET_Q(64);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT____Vcellinp__u_mac__b = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT____Vcellinp__u_mac__a = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__hit = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__lo_a = VL_RAND_RESET_I(2);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__lo_b = VL_RAND_RESET_I(2);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__weak = VL_RAND_RESET_I(2);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__ang_done = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__angle = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__back = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__weak_c = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gi = VL_RAND_RESET_Q(45);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gq = VL_RAND_RESET_Q(45);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gain = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__n = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT____VdfgTmp_h354d62a4__0 = 0;
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__ph = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__rc = VL_RAND_RESET_I(17);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__rs = VL_RAND_RESET_I(17);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__c0 = VL_RAND_RESET_I(17);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__c1 = VL_RAND_RESET_I(17);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__s0 = VL_RAND_RESET_I(17);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__s1 = VL_RAND_RESET_I(17);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__cf = VL_RAND_RESET_I(12);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__sf = VL_RAND_RESET_I(12);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__cn = VL_RAND_RESET_I(2);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__sn = VL_RAND_RESET_I(2);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__cb = VL_RAND_RESET_I(17);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__sb = VL_RAND_RESET_I(17);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__cp = VL_RAND_RESET_I(29);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__sp = VL_RAND_RESET_I(29);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__cv = VL_RAND_RESET_I(17);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_nco__DOT__sv = VL_RAND_RESET_I(17);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_mac__DOT__p_rr = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_mac__DOT__p_ii = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_mac__DOT__p_ri = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_mac__DOT__p_ir = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_mac__DOT__v = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_mac__DOT__first = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_mac__DOT__last = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_mac__DOT__cj = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__busy = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__run = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__i = VL_RAND_RESET_I(5);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__u = VL_RAND_RESET_Q(59);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__v = VL_RAND_RESET_Q(59);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__x0 = VL_RAND_RESET_Q(59);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__y0 = VL_RAND_RESET_Q(59);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__us = VL_RAND_RESET_Q(59);
    vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__vs = VL_RAND_RESET_Q(59);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__state = VL_RAND_RESET_I(2);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__m = VL_RAND_RESET_I(7);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__n = VL_RAND_RESET_I(5);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__ptr = VL_RAND_RESET_I(16);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state = VL_RAND_RESET_I(4);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__go = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__rho = VL_RAND_RESET_Q(64);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__rho0 = VL_RAND_RESET_Q(64);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__acc = VL_RAND_RESET_Q(64);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__is_chan = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__is_div = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__is_pass = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_waddr = VL_RAND_RESET_I(12);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_wdata = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__r_q = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__p_q = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__q_q = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__t_q = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_we = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_sat = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z_we = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z_sat = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__i = VL_RAND_RESET_I(12);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__o = VL_RAND_RESET_I(12);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__r_ram__a_wdata = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__r_ram__a_addr = VL_RAND_RESET_I(12);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__r_ram__a_we = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__p_ram__a_we = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__q_ram__a_wdata = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__q_ram__a_addr = VL_RAND_RESET_I(12);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__q_ram__a_we = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__t_ram__a_we = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_chan__x_rdata = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__run = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__v1 = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__p2 = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__p3 = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__pass_done = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__div_err = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__quot = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__dot = VL_RAND_RESET_Q(64);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_alu__b = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_alu__a = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_alu__k = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_dot__a = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_div__den = VL_RAND_RESET_Q(64);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT____Vcellinp__u_div__num = VL_RAND_RESET_Q(64);
    for (int __Vi0 = 0; __Vi0 < 4096; ++__Vi0) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__r_ram__DOT__mem[__Vi0] = VL_RAND_RESET_Q(48);
    }
    for (int __Vi0 = 0; __Vi0 < 4096; ++__Vi0) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__p_ram__DOT__mem[__Vi0] = VL_RAND_RESET_Q(48);
    }
    for (int __Vi0 = 0; __Vi0 < 4096; ++__Vi0) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__q_ram__DOT__mem[__Vi0] = VL_RAND_RESET_Q(48);
    }
    for (int __Vi0 = 0; __Vi0 < 4096; ++__Vi0) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__t_ram__DOT__mem[__Vi0] = VL_RAND_RESET_Q(48);
    }
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__state = VL_RAND_RESET_I(2);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__cnt = VL_RAND_RESET_I(12);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__p = VL_RAND_RESET_I(2);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__col_t = VL_RAND_RESET_I(16);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__out = VL_RAND_RESET_I(12);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__last_tap = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__v1 = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__f1 = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__l1 = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__c1 = VL_RAND_RESET_I(12);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__t1 = VL_RAND_RESET_I(16);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__xm = VL_RAND_RESET_I(7);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__inc2 = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__t2 = VL_RAND_RESET_I(16);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__v = VL_RAND_RESET_I(7);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__f = VL_RAND_RESET_I(7);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__l = VL_RAND_RESET_I(7);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__xa = VL_RAND_RESET_Q(60);
    VL_RAND_RESET_W(160, vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__g);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__c6 = VL_RAND_RESET_I(18);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__s6 = VL_RAND_RESET_I(18);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__p_ic = VL_RAND_RESET_Q(34);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__p_qs = VL_RAND_RESET_Q(34);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__p_is = VL_RAND_RESET_Q(34);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__p_qc = VL_RAND_RESET_Q(34);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__xa7 = VL_RAND_RESET_I(12);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__w8 = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__wsat8 = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__wi = VL_RAND_RESET_I(25);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__wq = VL_RAND_RESET_I(25);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__mac_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__mac_re = VL_RAND_RESET_Q(64);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__mac_im = VL_RAND_RESET_Q(64);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__yi = VL_RAND_RESET_I(25);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__yq = VL_RAND_RESET_I(25);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__ph = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__rc = VL_RAND_RESET_I(17);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__rs = VL_RAND_RESET_I(17);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__c0 = VL_RAND_RESET_I(17);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__c1 = VL_RAND_RESET_I(17);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__s0 = VL_RAND_RESET_I(17);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__s1 = VL_RAND_RESET_I(17);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__cf = VL_RAND_RESET_I(12);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__sf = VL_RAND_RESET_I(12);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__cn = VL_RAND_RESET_I(2);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__sn = VL_RAND_RESET_I(2);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__cb = VL_RAND_RESET_I(17);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__sb = VL_RAND_RESET_I(17);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__cp = VL_RAND_RESET_I(29);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__sp = VL_RAND_RESET_I(29);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__cv = VL_RAND_RESET_I(17);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_nco__DOT__sv = VL_RAND_RESET_I(17);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_mac__DOT__p_rr = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_mac__DOT__p_ii = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_mac__DOT__p_ri = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_mac__DOT__p_ir = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_mac__DOT__v = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_mac__DOT__first = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_mac__DOT__last = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__u_mac__DOT__cj = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__v = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__s = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__pi = VL_RAND_RESET_Q(57);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__pq = VL_RAND_RESET_Q(57);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__ai = VL_RAND_RESET_Q(40);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__aq = VL_RAND_RESET_Q(40);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__ri = VL_RAND_RESET_I(25);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_alu__DOT__rq = VL_RAND_RESET_I(25);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__m_im = VL_RAND_RESET_Q(64);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__p_rr = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__p_ii = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__p_ri = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__p_ir = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__v = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__first = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__last = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_dot__DOT__cj = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__state = VL_RAND_RESET_I(2);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__cnt = VL_RAND_RESET_I(5);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__rem = VL_RAND_RESET_Q(64);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__d = VL_RAND_RESET_Q(64);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__low = VL_RAND_RESET_I(16);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__bad = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__next = VL_RAND_RESET_Q(64);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__fits = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state = VL_RAND_RESET_I(3);
    vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__row = VL_RAND_RESET_I(7);
    vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__col = VL_RAND_RESET_I(5);
    vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state = VL_RAND_RESET_I(3);
    vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__row = VL_RAND_RESET_I(7);
    vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__col = VL_RAND_RESET_I(5);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__state = VL_RAND_RESET_I(3);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt = VL_RAND_RESET_I(5);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__stage = VL_RAND_RESET_I(3);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__scaling = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__inv = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 32; ++__Vi0) {
        vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[__Vi0] = VL_RAND_RESET_Q(48);
    }
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__bitrev__Vstatic__i = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q = VL_RAND_RESET_Q(48);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__half = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__rest = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__pos = VL_RAND_RESET_I(5);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ia = VL_RAND_RESET_I(5);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ib = VL_RAND_RESET_I(5);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__k = VL_RAND_RESET_I(4);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cos_k = VL_RAND_RESET_I(18);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__sin_k = VL_RAND_RESET_I(18);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ar = VL_RAND_RESET_I(24);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ai = VL_RAND_RESET_I(24);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__br = VL_RAND_RESET_I(24);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__bi = VL_RAND_RESET_I(24);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__wr = VL_RAND_RESET_I(18);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__wi = VL_RAND_RESET_I(18);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__p_rr = VL_RAND_RESET_Q(42);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__p_ii = VL_RAND_RESET_Q(42);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__p_ri = VL_RAND_RESET_Q(42);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__p_ir = VL_RAND_RESET_Q(42);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__tr = VL_RAND_RESET_I(25);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ti = VL_RAND_RESET_I(25);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__xr = VL_RAND_RESET_I(25);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__xi = VL_RAND_RESET_I(25);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__yr = VL_RAND_RESET_I(25);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__yi = VL_RAND_RESET_I(25);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__last_word = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__last_bfly = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__widx = VL_RAND_RESET_I(5);
    vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT____Vlvbound_h2bcd5178__0 = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 4096; ++__Vi0) {
        vlSelf->tb_matrix__DOT__dut__DOT__grid_ram__DOT__mem[__Vi0] = VL_RAND_RESET_Q(48);
    }
    vlSelf->tb_matrix__DOT__dut__DOT__u_train__DOT__busy = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_train__DOT__t = VL_RAND_RESET_I(12);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__state = VL_RAND_RESET_I(2);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__n = VL_RAND_RESET_I(5);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__j = VL_RAND_RESET_I(8);
    vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__last_j = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_quant__DOT__m_sof = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__Vstatic__r = VL_RAND_RESET_I(21);
    vlSelf->tb_matrix__DOT__dut__DOT__u_quant__DOT__i = VL_RAND_RESET_I(17);
    vlSelf->tb_matrix__DOT__dut__DOT__u_quant__DOT__q = VL_RAND_RESET_I(17);
    for (int __Vi0 = 0; __Vi0 < 8704; ++__Vi0) {
        vlSelf->tb_matrix__DOT__dut__DOT__tx_ram__DOT__mem[__Vi0] = VL_RAND_RESET_I(32);
    }
    vlSelf->tb_matrix__DOT__dut__DOT__tx_ram__DOT____Vlvbound_h841c02ce__0 = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__state = VL_RAND_RESET_I(2);
    vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__idx = VL_RAND_RESET_I(12);
    vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__pending = VL_RAND_RESET_I(1);
    vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__got = VL_RAND_RESET_I(2);
    vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__bits = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__errors = VL_RAND_RESET_I(32);
    vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__diff = VL_RAND_RESET_I(2);
    vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__wrong = VL_RAND_RESET_I(2);
    vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__wide__3__Vfuncout = VL_RAND_RESET_Q(48);
    vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__wide__3__w = VL_RAND_RESET_I(32);
    vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__wide__4__Vfuncout = VL_RAND_RESET_Q(48);
    vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_est__DOT__wide__4__w = VL_RAND_RESET_I(32);
    vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__25__Vfuncout = VL_RAND_RESET_I(18);
    vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__25__k = VL_RAND_RESET_I(4);
    vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__26__Vfuncout = VL_RAND_RESET_I(18);
    vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__26__k = VL_RAND_RESET_I(4);
    vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__27__Vfuncout = VL_RAND_RESET_I(18);
    vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__27__k = VL_RAND_RESET_I(4);
    vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__28__Vfuncout = VL_RAND_RESET_I(18);
    vlSelf->__Vfunc_tb_matrix__DOT__dut__DOT__u_fft__DOT__qcos__28__k = VL_RAND_RESET_I(4);
    vlSelf->__Vtrigprevexpr___TOP__tb_matrix__DOT__clk__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr_hfbe39971__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr_h9328e9bb__0 = VL_RAND_RESET_I(1);
    vlSelf->__VactDidInit = 0;
    for (int __Vi0 = 0; __Vi0 < 6; ++__Vi0) {
        vlSelf->__Vm_traceActivity[__Vi0] = 0;
    }
}
