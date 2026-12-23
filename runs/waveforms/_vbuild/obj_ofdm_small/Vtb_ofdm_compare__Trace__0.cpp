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
        bufp->chgCData(oldp+5,(vlSelf->tb_ofdm_compare__DOT__tx_addr),8);
        bufp->chgCData(oldp+6,(vlSelf->tb_ofdm_compare__DOT__rx_addr),8);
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
        bufp->chgCData(oldp+309,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__idx),7);
        bufp->chgCData(oldp+310,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__map_index),7);
        bufp->chgCData(oldp+311,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__idx),7);
        bufp->chgQData(oldp+312,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__map_data),48);
        bufp->chgBit(oldp+314,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__fill_done));
        bufp->chgBit(oldp+315,((3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state))));
        bufp->chgBit(oldp+316,((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state))));
        bufp->chgCData(oldp+317,((0xffU & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__ptr))),8);
        bufp->chgIData(oldp+318,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rx_rdata),32);
        bufp->chgCData(oldp+319,((((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__m) 
                                   << 3U) | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__n))),7);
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
        bufp->chgCData(oldp+326,((((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row) 
                                   << 3U) | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__col))),7);
        bufp->chgCData(oldp+327,((((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row) 
                                   << 3U) | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__col))),7);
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
                                & (0xfU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row)))));
        bufp->chgBit(oldp+338,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__t_sv));
        bufp->chgBit(oldp+339,((3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state))));
        bufp->chgBit(oldp+340,((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state))));
        bufp->chgBit(oldp+341,(((0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state)) 
                                & (0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate)))));
        bufp->chgBit(oldp+342,(((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state)) 
                                & (0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row)))));
        bufp->chgBit(oldp+343,(((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state)) 
                                & (0xfU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row)))));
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
                                    & (0xfU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row)))
                                 : ((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state)) 
                                    & (0xfU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row))))));
        bufp->chgBit(oldp+351,((4U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state))));
        bufp->chgBit(oldp+352,(((0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))
                                 ? (3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state))
                                 : (3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state)))));
        bufp->chgBit(oldp+353,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__fft_sat));
        bufp->chgBit(oldp+354,((6U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state))));
        bufp->chgBit(oldp+355,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__eq_we));
        bufp->chgCData(oldp+356,((((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__row) 
                                   << 3U) | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__col))),7);
        bufp->chgCData(oldp+357,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__eq_waddr),7);
        bufp->chgQData(oldp+358,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__eq_wdata),48);
        bufp->chgBit(oldp+360,((3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))));
        bufp->chgCData(oldp+361,(((0x78U & (((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j) 
                                             - (IData)(2U)) 
                                            << 3U)) 
                                  | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__n))),7);
        bufp->chgBit(oldp+362,((1U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tstate))));
        bufp->chgBit(oldp+363,((1U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))));
        bufp->chgBit(oldp+364,((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state))));
        bufp->chgBit(oldp+365,(((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state)) 
                                & ((0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__n)) 
                                   & (0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j))))));
        bufp->chgBit(oldp+366,(((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state)) 
                                & ((7U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__n)) 
                                   & (0x11U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j))))));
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
        bufp->chgBit(oldp+374,(vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__grid_ram__a_we));
        bufp->chgCData(oldp+375,(vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__grid_ram__a_addr),7);
        bufp->chgQData(oldp+376,(vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__grid_ram__a_wdata),48);
        bufp->chgCData(oldp+378,(((3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))
                                   ? (((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__row) 
                                       << 3U) | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__col))
                                   : ((0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))
                                       ? (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__idx)
                                       : ((0x78U & 
                                           (((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j) 
                                             - (IData)(2U)) 
                                            << 3U)) 
                                          | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__n))))),7);
        bufp->chgCData(oldp+379,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__ref_bit_ram__DOT__a_rdata),2);
        bufp->chgIData(oldp+380,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rx_ram__DOT__a_rdata),32);
        bufp->chgWData(oldp+381,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__a_rdata),80);
        bufp->chgWData(oldp+384,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem[0]),80);
        bufp->chgWData(oldp+387,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem[1]),80);
        bufp->chgWData(oldp+390,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem[2]),80);
        bufp->chgWData(oldp+393,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem[3]),80);
        bufp->chgCData(oldp+396,((0xffU & (IData)(vlSelf->tb_ofdm_compare__DOT__tx_len))),8);
        bufp->chgIData(oldp+397,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tx_ram__DOT__a_rdata),32);
        bufp->chgBit(oldp+398,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__pending));
        bufp->chgCData(oldp+399,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__got),2);
        bufp->chgCData(oldp+400,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__diff),2);
        bufp->chgCData(oldp+401,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__wrong),2);
        bufp->chgBit(oldp+402,(((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tstate)) 
                                & (4U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state)))));
        bufp->chgBit(oldp+403,((0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state))));
        bufp->chgBit(oldp+404,((3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state))));
        bufp->chgCData(oldp+405,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state),2);
        bufp->chgCData(oldp+406,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__n),3);
        bufp->chgCData(oldp+407,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j),5);
        bufp->chgCData(oldp+408,((0x1fU & ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j) 
                                           - (IData)(2U)))),5);
        bufp->chgBit(oldp+409,((0x11U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j))));
        bufp->chgBit(oldp+410,((0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state))));
        bufp->chgCData(oldp+411,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state),2);
        bufp->chgCData(oldp+412,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__m),4);
        bufp->chgCData(oldp+413,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__n),3);
        bufp->chgSData(oldp+414,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__ptr),16);
        bufp->chgBit(oldp+415,((0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__state))));
        bufp->chgBit(oldp+416,(((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__state)) 
                                & (0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__idx)))));
        bufp->chgBit(oldp+417,(((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__state)) 
                                & (0x7fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__idx)))));
        bufp->chgCData(oldp+418,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__state),2);
        bufp->chgBit(oldp+419,((0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state))));
        bufp->chgCData(oldp+420,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state),3);
        bufp->chgCData(oldp+421,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__row),4);
        bufp->chgCData(oldp+422,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__col),3);
        bufp->chgBit(oldp+423,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_en));
        bufp->chgIData(oldp+424,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_ph),32);
        bufp->chgIData(oldp+425,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__yr),24);
        bufp->chgIData(oldp+426,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__yi),24);
        bufp->chgSData(oldp+427,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__gi),16);
        bufp->chgSData(oldp+428,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__gq),16);
        bufp->chgIData(oldp+429,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hr),24);
        bufp->chgIData(oldp+430,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hi),24);
        bufp->chgBit(oldp+431,((1U & ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__v) 
                                      >> 3U))));
        bufp->chgIData(oldp+432,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_cos),18);
        bufp->chgIData(oldp+433,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_sin),18);
        bufp->chgSData(oldp+434,((0xffffU & ((IData)(0xaU) 
                                             + ((IData)(0x12U) 
                                                * (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__col))))),16);
        bufp->chgSData(oldp+435,((0xffffU & vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_rdata[0U])),16);
        bufp->chgIData(oldp+436,(((vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_rdata[1U] 
                                   << 0x10U) | (vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_rdata[0U] 
                                                >> 0x10U))),32);
        bufp->chgSData(oldp+437,((vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_rdata[1U] 
                                  >> 0x10U)),16);
        bufp->chgSData(oldp+438,((0xffffU & vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_rdata[2U])),16);
        bufp->chgIData(oldp+439,(VL_MULS_III(32, ((
                                                   vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_rdata[1U] 
                                                   << 0x10U) 
                                                  | (vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_rdata[0U] 
                                                     >> 0x10U)), 
                                             (0xffffU 
                                              & ((IData)(0xaU) 
                                                 + 
                                                 ((IData)(0x12U) 
                                                  * (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__col)))))),32);
        bufp->chgIData(oldp+440,(VL_SHIFTL_III(32,32,32, 
                                               ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__row) 
                                                * (0xffffU 
                                                   & vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_rdata[0U])), 0x1cU)),32);
        bufp->chgQData(oldp+441,((0xfffffffffULL & 
                                  (VL_MULS_QQQ(36, 
                                               (0xfffffffffULL 
                                                & VL_EXTENDS_QI(36,16, (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__gi))), 
                                               (0xfffffffffULL 
                                                & VL_EXTENDS_QI(36,18, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_cos))) 
                                   - VL_MULS_QQQ(36, 
                                                 (0xfffffffffULL 
                                                  & VL_EXTENDS_QI(36,16, (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__gq))), 
                                                 (0xfffffffffULL 
                                                  & VL_EXTENDS_QI(36,18, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_sin)))))),36);
        bufp->chgQData(oldp+443,((0xfffffffffULL & 
                                  (VL_MULS_QQQ(36, 
                                               (0xfffffffffULL 
                                                & VL_EXTENDS_QI(36,16, (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__gi))), 
                                               (0xfffffffffULL 
                                                & VL_EXTENDS_QI(36,18, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_sin))) 
                                   + VL_MULS_QQQ(36, 
                                                 (0xfffffffffULL 
                                                  & VL_EXTENDS_QI(36,16, (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__gq))), 
                                                 (0xfffffffffULL 
                                                  & VL_EXTENDS_QI(36,18, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_cos)))))),36);
        bufp->chgQData(oldp+445,((0xffffffffffffULL 
                                  & (VL_MULS_QQQ(48, 
                                                 (0xffffffffffffULL 
                                                  & VL_EXTENDS_QI(48,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__yr)), 
                                                 (0xffffffffffffULL 
                                                  & VL_EXTENDS_QI(48,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hr))) 
                                     + VL_MULS_QQQ(48, 
                                                   (0xffffffffffffULL 
                                                    & VL_EXTENDS_QI(48,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__yi)), 
                                                   (0xffffffffffffULL 
                                                    & VL_EXTENDS_QI(48,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hi)))))),48);
        bufp->chgQData(oldp+447,((0xffffffffffffULL 
                                  & (VL_MULS_QQQ(48, 
                                                 (0xffffffffffffULL 
                                                  & VL_EXTENDS_QI(48,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__yi)), 
                                                 (0xffffffffffffULL 
                                                  & VL_EXTENDS_QI(48,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hr))) 
                                     - VL_MULS_QQQ(48, 
                                                   (0xffffffffffffULL 
                                                    & VL_EXTENDS_QI(48,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__yr)), 
                                                   (0xffffffffffffULL 
                                                    & VL_EXTENDS_QI(48,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hi)))))),48);
        bufp->chgQData(oldp+449,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__sat24__Vstatic__s),48);
        bufp->chgBit(oldp+451,(((4U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state)) 
                                & (0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt)))));
        bufp->chgBit(oldp+452,(((4U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state)) 
                                & (0xfU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt)))));
        bufp->chgCData(oldp+453,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state),3);
        bufp->chgCData(oldp+454,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt),4);
        bufp->chgCData(oldp+455,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__stage),4);
        bufp->chgBit(oldp+456,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__scaling));
        bufp->chgBit(oldp+457,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__inv));
        bufp->chgQData(oldp+458,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem[0]),48);
        bufp->chgQData(oldp+460,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem[1]),48);
        bufp->chgQData(oldp+462,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem[2]),48);
        bufp->chgQData(oldp+464,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem[3]),48);
        bufp->chgQData(oldp+466,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem[4]),48);
        bufp->chgQData(oldp+468,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem[5]),48);
        bufp->chgQData(oldp+470,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem[6]),48);
        bufp->chgQData(oldp+472,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem[7]),48);
        bufp->chgQData(oldp+474,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem[8]),48);
        bufp->chgQData(oldp+476,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem[9]),48);
        bufp->chgQData(oldp+478,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem[10]),48);
        bufp->chgQData(oldp+480,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem[11]),48);
        bufp->chgQData(oldp+482,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem[12]),48);
        bufp->chgQData(oldp+484,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem[13]),48);
        bufp->chgQData(oldp+486,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem[14]),48);
        bufp->chgQData(oldp+488,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem[15]),48);
        bufp->chgIData(oldp+490,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bitrev__Vstatic__i),32);
        bufp->chgQData(oldp+491,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q),48);
        bufp->chgBit(oldp+493,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__half));
        bufp->chgBit(oldp+494,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__rest));
        bufp->chgCData(oldp+495,((0xfU & ((IData)(1U) 
                                          << (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__stage)))),4);
        bufp->chgCData(oldp+496,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__pos),4);
        bufp->chgCData(oldp+497,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ia),4);
        bufp->chgCData(oldp+498,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ib),4);
        bufp->chgCData(oldp+499,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__k),6);
        bufp->chgIData(oldp+500,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cos_k),18);
        bufp->chgIData(oldp+501,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__sin_k),18);
        bufp->chgIData(oldp+502,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ar),24);
        bufp->chgIData(oldp+503,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ai),24);
        bufp->chgIData(oldp+504,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__br),24);
        bufp->chgIData(oldp+505,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bi),24);
        bufp->chgIData(oldp+506,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__wr),18);
        bufp->chgIData(oldp+507,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__wi),18);
        bufp->chgQData(oldp+508,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__p_rr),42);
        bufp->chgQData(oldp+510,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__p_ii),42);
        bufp->chgQData(oldp+512,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__p_ri),42);
        bufp->chgQData(oldp+514,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__p_ir),42);
        bufp->chgIData(oldp+516,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__tr),25);
        bufp->chgIData(oldp+517,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ti),25);
        bufp->chgIData(oldp+518,((0xffffffU & vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__tr)),24);
        bufp->chgIData(oldp+519,((0xffffffU & vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ti)),24);
        bufp->chgBit(oldp+520,((2U > (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__stage))));
        bufp->chgIData(oldp+521,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__xr),25);
        bufp->chgIData(oldp+522,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__xi),25);
        bufp->chgIData(oldp+523,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__yr),25);
        bufp->chgIData(oldp+524,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__yi),25);
        bufp->chgBit(oldp+525,((0xfU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt))));
        bufp->chgBit(oldp+526,((7U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt))));
        bufp->chgCData(oldp+527,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__widx),4);
        bufp->chgBit(oldp+528,(((1U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate)) 
                                & (3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state)))));
        bufp->chgBit(oldp+529,((0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state))));
        bufp->chgCData(oldp+530,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state),3);
        bufp->chgCData(oldp+531,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row),4);
        bufp->chgCData(oldp+532,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__col),3);
        bufp->chgBit(oldp+533,((0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state))));
        bufp->chgCData(oldp+534,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state),3);
        bufp->chgCData(oldp+535,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row),4);
        bufp->chgCData(oldp+536,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__col),3);
        bufp->chgBit(oldp+537,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__busy));
        bufp->chgBit(oldp+538,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__done));
        bufp->chgBit(oldp+539,(((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__ref_bit_ram__a_we) 
                                & (0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__idx)))));
        bufp->chgBit(oldp+540,(((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__ref_bit_ram__a_we) 
                                & (0x7fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__idx)))));
        bufp->chgIData(oldp+541,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__s),32);
        bufp->chgIData(oldp+542,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__s1),32);
        bufp->chgBit(oldp+543,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__m_sof));
        bufp->chgIData(oldp+544,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__Vstatic__r),21);
        bufp->chgIData(oldp+545,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__i),17);
        bufp->chgIData(oldp+546,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q),17);
    }
    bufp->chgBit(oldp+547,(vlSelf->tb_ofdm_compare__DOT__clk));
    bufp->chgIData(oldp+548,(vlSelf->tb_ofdm_compare__DOT____Vcellinp__dut__rxw_wdata),32);
    bufp->chgWData(oldp+549,(vlSelf->tb_ofdm_compare__DOT____Vcellinp__dut__csi_wdata),80);
    bufp->chgBit(oldp+552,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__go_tx));
    bufp->chgBit(oldp+553,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__go_rx));
    bufp->chgBit(oldp+554,((((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT____VdfgTmp_h833f2c5f__0) 
                             & (0U == (3U & vlSelf->tb_ofdm_compare__DOT__mode))) 
                            | ((3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate)) 
                               & (6U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state))))));
    bufp->chgBit(oldp+555,(((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT____VdfgTmp_h833f2c5f__0) 
                            & (1U == (3U & vlSelf->tb_ofdm_compare__DOT__mode)))));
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
