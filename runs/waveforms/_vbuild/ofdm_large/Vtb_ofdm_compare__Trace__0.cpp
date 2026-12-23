// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals
#include "verilated_fst_c.h"
#include "Vtb_ofdm_compare__Syms.h"


void Vtb_ofdm_compare___024root__trace_chg_0_sub_0(Vtb_ofdm_compare___024root* vlSelf, VerilatedFst::Buffer* bufp);

void Vtb_ofdm_compare___024root__trace_chg_0(void* voidSelf, VerilatedFst::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root__trace_chg_0\n"); );
    // Init
    Vtb_ofdm_compare___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_ofdm_compare___024root*>(voidSelf);
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    if (VL_UNLIKELY(!vlSymsp->__Vm_activity)) return;
    // Body
    Vtb_ofdm_compare___024root__trace_chg_0_sub_0((&vlSymsp->TOP), bufp);
}

void Vtb_ofdm_compare___024root__trace_chg_0_sub_0(Vtb_ofdm_compare___024root* vlSelf, VerilatedFst::Buffer* bufp) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root__trace_chg_0_sub_0\n"); );
    // Init
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode + 1);
    // Body
    if (VL_UNLIKELY((vlSelf->__Vm_traceActivity[1U] 
                     | vlSelf->__Vm_traceActivity[2U]))) {
        bufp->chgBit(oldp+0,(vlSelf->tb_ofdm_compare__DOT__rst));
        bufp->chgBit(oldp+1,(vlSelf->tb_ofdm_compare__DOT__tx_start));
        bufp->chgBit(oldp+2,(vlSelf->tb_ofdm_compare__DOT__rx_start));
        bufp->chgBit(oldp+3,(vlSelf->tb_ofdm_compare__DOT__rx_we));
        bufp->chgBit(oldp+4,(vlSelf->tb_ofdm_compare__DOT__csi_we));
        bufp->chgSData(oldp+5,(vlSelf->tb_ofdm_compare__DOT__tx_addr),13);
        bufp->chgSData(oldp+6,(vlSelf->tb_ofdm_compare__DOT__rx_addr),13);
        bufp->chgCData(oldp+7,(vlSelf->tb_ofdm_compare__DOT__idx),2);
        bufp->chgWData(oldp+8,(vlSelf->tb_ofdm_compare__DOT__taps[0]),80);
        bufp->chgWData(oldp+11,(vlSelf->tb_ofdm_compare__DOT__taps[1]),80);
        bufp->chgWData(oldp+14,(vlSelf->tb_ofdm_compare__DOT__taps[2]),80);
        bufp->chgWData(oldp+17,(vlSelf->tb_ofdm_compare__DOT__taps[3]),80);
        bufp->chgWData(oldp+20,(vlSelf->tb_ofdm_compare__DOT__txout_file),2048);
        bufp->chgWData(oldp+84,(vlSelf->tb_ofdm_compare__DOT__rxfile),2048);
        bufp->chgWData(oldp+148,(vlSelf->tb_ofdm_compare__DOT__tapfile),2048);
        bufp->chgWData(oldp+212,(vlSelf->tb_ofdm_compare__DOT__vcdfile),2048);
        bufp->chgIData(oldp+276,(vlSelf->tb_ofdm_compare__DOT__mode),32);
        bufp->chgIData(oldp+277,(vlSelf->tb_ofdm_compare__DOT__count),32);
        bufp->chgIData(oldp+278,(vlSelf->tb_ofdm_compare__DOT__offset),32);
        bufp->chgIData(oldp+279,(vlSelf->tb_ofdm_compare__DOT__i),32);
        bufp->chgIData(oldp+280,(vlSelf->tb_ofdm_compare__DOT__seed),32);
        bufp->chgIData(oldp+281,(vlSelf->tb_ofdm_compare__DOT__fd),32);
        bufp->chgIData(oldp+282,(vlSelf->tb_ofdm_compare__DOT__phase),32);
        bufp->chgCData(oldp+283,((3U & vlSelf->tb_ofdm_compare__DOT__mode)),2);
        bufp->chgSData(oldp+284,((0xffffU & vlSelf->tb_ofdm_compare__DOT__offset)),16);
        bufp->chgCData(oldp+285,((7U & vlSelf->tb_ofdm_compare__DOT__count)),3);
    }
    if (VL_UNLIKELY(vlSelf->__Vm_traceActivity[3U])) {
        bufp->chgBit(oldp+286,((4U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tstate))));
        bufp->chgBit(oldp+287,((5U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))));
        bufp->chgSData(oldp+288,(vlSelf->tb_ofdm_compare__DOT__tx_len),16);
        bufp->chgIData(oldp+289,(vlSelf->tb_ofdm_compare__DOT__txr_rdata),32);
        bufp->chgIData(oldp+290,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__bits),32);
        bufp->chgIData(oldp+291,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__errors),32);
        bufp->chgIData(oldp+292,(vlSelf->tb_ofdm_compare__DOT__tx_cyc),32);
        bufp->chgIData(oldp+293,(vlSelf->tb_ofdm_compare__DOT__rx_cyc),32);
        bufp->chgIData(oldp+294,(vlSelf->tb_ofdm_compare__DOT__clip_tx),32);
        bufp->chgIData(oldp+295,(vlSelf->tb_ofdm_compare__DOT__clip_rx),32);
        bufp->chgBit(oldp+296,((0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tstate))));
        bufp->chgBit(oldp+297,((0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))));
        bufp->chgCData(oldp+298,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tstate),3);
        bufp->chgCData(oldp+299,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate),3);
        bufp->chgBit(oldp+300,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__idle));
        bufp->chgCData(oldp+301,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__tp),2);
        bufp->chgWData(oldp+302,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_rdata),80);
        bufp->chgBit(oldp+305,(vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__ref_bit_ram__a_we));
        bufp->chgBit(oldp+306,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__map_valid));
        bufp->chgCData(oldp+307,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__prbs_data),2);
        bufp->chgCData(oldp+308,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__ref_rdata),2);
        bufp->chgSData(oldp+309,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__idx),12);
        bufp->chgSData(oldp+310,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__map_index),12);
        bufp->chgSData(oldp+311,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__idx),12);
        bufp->chgQData(oldp+312,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__map_data),48);
        bufp->chgBit(oldp+314,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__fill_done));
        bufp->chgBit(oldp+315,((3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state))));
        bufp->chgBit(oldp+316,((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state))));
        bufp->chgSData(oldp+317,((0x1fffU & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__ptr))),13);
        bufp->chgIData(oldp+318,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rx_rdata),32);
        bufp->chgSData(oldp+319,((((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__m) 
                                   << 5U) | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__n))),12);
        bufp->chgQData(oldp+320,((((QData)((IData)(
                                                   (0xfU 
                                                    & (- (IData)(
                                                                 (vlSelf->tb_ofdm_compare__DOT__dut__DOT__rx_rdata 
                                                                  >> 0x1fU)))))) 
                                   << 0x2cU) | (((QData)((IData)(
                                                                 (vlSelf->tb_ofdm_compare__DOT__dut__DOT__rx_rdata 
                                                                  >> 0x10U))) 
                                                 << 0x1cU) 
                                                | (QData)((IData)(
                                                                  ((0xf00000U 
                                                                    & ((- (IData)(
                                                                                (1U 
                                                                                & (vlSelf->tb_ofdm_compare__DOT__dut__DOT__rx_rdata 
                                                                                >> 0xfU)))) 
                                                                       << 0x14U)) 
                                                                   | (0xffff0U 
                                                                      & (vlSelf->tb_ofdm_compare__DOT__dut__DOT__rx_rdata 
                                                                         << 4U)))))))),48);
        bufp->chgBit(oldp+322,((4U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state))));
        bufp->chgBit(oldp+323,(((3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state)) 
                                & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__t_sv))));
        bufp->chgBit(oldp+324,((4U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state))));
        bufp->chgBit(oldp+325,(((3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state)) 
                                & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__r_sv))));
        bufp->chgSData(oldp+326,((((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row) 
                                   << 5U) | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__col))),12);
        bufp->chgSData(oldp+327,((((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row) 
                                   << 5U) | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__col))),12);
        bufp->chgQData(oldp+328,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem
                                 [vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt]),48);
        bufp->chgQData(oldp+330,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__grid_a),48);
        bufp->chgQData(oldp+332,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__grid_b),48);
        bufp->chgBit(oldp+334,((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state))));
        bufp->chgBit(oldp+335,(((0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate)) 
                                & (0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state)))));
        bufp->chgBit(oldp+336,(((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state)) 
                                & (0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row)))));
        bufp->chgBit(oldp+337,(((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state)) 
                                & (0x7fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row)))));
        bufp->chgBit(oldp+338,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__t_sv));
        bufp->chgBit(oldp+339,((3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state))));
        bufp->chgBit(oldp+340,((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state))));
        bufp->chgBit(oldp+341,(((0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state)) 
                                & (0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate)))));
        bufp->chgBit(oldp+342,(((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state)) 
                                & (0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row)))));
        bufp->chgBit(oldp+343,(((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state)) 
                                & (0x7fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row)))));
        bufp->chgBit(oldp+344,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__r_sv));
        bufp->chgBit(oldp+345,((3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state))));
        bufp->chgBit(oldp+346,((0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))));
        bufp->chgBit(oldp+347,(((0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))
                                 ? (2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state))
                                 : (2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state)))));
        bufp->chgBit(oldp+348,((0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state))));
        bufp->chgBit(oldp+349,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__f_ssof));
        bufp->chgBit(oldp+350,(((0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))
                                 ? ((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state)) 
                                    & (0x7fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row)))
                                 : ((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state)) 
                                    & (0x7fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row))))));
        bufp->chgBit(oldp+351,((4U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state))));
        bufp->chgBit(oldp+352,(((0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))
                                 ? (3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state))
                                 : (3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state)))));
        bufp->chgBit(oldp+353,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__fft_sat));
        bufp->chgBit(oldp+354,((6U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state))));
        bufp->chgBit(oldp+355,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__eq_we));
        bufp->chgSData(oldp+356,((((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__row) 
                                   << 5U) | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__col))),12);
        bufp->chgSData(oldp+357,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__eq_waddr),12);
        bufp->chgQData(oldp+358,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__eq_wdata),48);
        bufp->chgBit(oldp+360,((3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))));
        bufp->chgSData(oldp+361,(((0xfe0U & (((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j) 
                                              - (IData)(0x10U)) 
                                             << 5U)) 
                                  | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__n))),12);
        bufp->chgBit(oldp+362,((1U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tstate))));
        bufp->chgBit(oldp+363,((1U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))));
        bufp->chgBit(oldp+364,((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state))));
        bufp->chgBit(oldp+365,(((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state)) 
                                & ((0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__n)) 
                                   & (0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j))))));
        bufp->chgBit(oldp+366,(((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state)) 
                                & ((0x1fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__n)) 
                                   & (0x8fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j))))));
        bufp->chgBit(oldp+367,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__q_valid));
        bufp->chgBit(oldp+368,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__q_eof));
        bufp->chgBit(oldp+369,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__q_clip));
        bufp->chgIData(oldp+370,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__q_data),32);
        bufp->chgBit(oldp+371,((3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__state))));
        bufp->chgBit(oldp+372,((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__state))));
        bufp->chgCData(oldp+373,(((2U & ((IData)((vlSelf->tb_ofdm_compare__DOT__dut__DOT__grid_b 
                                                  >> 0x2fU)) 
                                         << 1U)) | 
                                  (1U & (IData)((vlSelf->tb_ofdm_compare__DOT__dut__DOT__grid_b 
                                                 >> 0x17U))))),2);
    }
    bufp->chgBit(oldp+374,(vlSelf->tb_ofdm_compare__DOT__clk));
    bufp->chgIData(oldp+375,(vlSelf->tb_ofdm_compare__DOT____Vcellinp__dut__rxw_wdata),32);
    bufp->chgWData(oldp+376,(vlSelf->tb_ofdm_compare__DOT____Vcellinp__dut__csi_wdata),80);
    bufp->chgBit(oldp+379,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__go_tx));
    bufp->chgBit(oldp+380,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__go_rx));
    bufp->chgBit(oldp+381,((((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT____VdfgTmp_h833f2c5f__0) 
                             & (0U == (3U & vlSelf->tb_ofdm_compare__DOT__mode))) 
                            | ((3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate)) 
                               & (6U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state))))));
}

void Vtb_ofdm_compare___024root__trace_cleanup(void* voidSelf, VerilatedFst* /*unused*/) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root__trace_cleanup\n"); );
    // Init
    Vtb_ofdm_compare___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_ofdm_compare___024root*>(voidSelf);
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    // Body
    vlSymsp->__Vm_activity = false;
    vlSymsp->TOP.__Vm_traceActivity[0U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[1U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[2U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[3U] = 0U;
}
