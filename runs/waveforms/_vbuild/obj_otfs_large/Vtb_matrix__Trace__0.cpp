// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals
#include "verilated_fst_c.h"
#include "Vtb_matrix__Syms.h"


void Vtb_matrix___024root__trace_chg_0_sub_0(Vtb_matrix___024root* vlSelf, VerilatedFst::Buffer* bufp);

void Vtb_matrix___024root__trace_chg_0(void* voidSelf, VerilatedFst::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root__trace_chg_0\n"); );
    // Init
    Vtb_matrix___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_matrix___024root*>(voidSelf);
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    if (VL_UNLIKELY(!vlSymsp->__Vm_activity)) return;
    // Body
    Vtb_matrix___024root__trace_chg_0_sub_0((&vlSymsp->TOP), bufp);
}

void Vtb_matrix___024root__trace_chg_0_sub_0(Vtb_matrix___024root* vlSelf, VerilatedFst::Buffer* bufp) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root__trace_chg_0_sub_0\n"); );
    // Init
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode + 1);
    VlWide<3>/*95:0*/ __Vtemp_1;
    // Body
    if (VL_UNLIKELY(vlSelf->__Vm_traceActivity[0U])) {
        bufp->chgSData(oldp+0,(vlSelf->tb_matrix__DOT____Vcellinp__dut__rx_timing),16);
        bufp->chgCData(oldp+1,(vlSelf->tb_matrix__DOT____Vcellinp__dut__csi_count),3);
        bufp->chgBit(oldp+2,((0xffffU == (IData)(vlSelf->tb_matrix__DOT____Vcellinp__dut__rx_timing))));
        bufp->chgBit(oldp+3,(vlSelf->tb_matrix__DOT__dut__DOT__rx_sync_bad));
    }
    if (VL_UNLIKELY((vlSelf->__Vm_traceActivity[1U] 
                     | vlSelf->__Vm_traceActivity[2U]))) {
        bufp->chgBit(oldp+4,(vlSelf->tb_matrix__DOT__rst));
        bufp->chgBit(oldp+5,(vlSelf->tb_matrix__DOT__tx_start));
        bufp->chgBit(oldp+6,(vlSelf->tb_matrix__DOT__rx_start));
        bufp->chgBit(oldp+7,(vlSelf->tb_matrix__DOT__rx_we));
        bufp->chgBit(oldp+8,(vlSelf->tb_matrix__DOT__csi_we));
        bufp->chgSData(oldp+9,(vlSelf->tb_matrix__DOT__addr),14);
        bufp->chgCData(oldp+10,(vlSelf->tb_matrix__DOT__idx),2);
        bufp->chgCData(oldp+11,(vlSelf->tb_matrix__DOT__raddr),2);
        bufp->chgWData(oldp+12,(vlSelf->tb_matrix__DOT__taps[0]),80);
        bufp->chgWData(oldp+15,(vlSelf->tb_matrix__DOT__taps[1]),80);
        bufp->chgWData(oldp+18,(vlSelf->tb_matrix__DOT__taps[2]),80);
        bufp->chgWData(oldp+21,(vlSelf->tb_matrix__DOT__taps[3]),80);
        bufp->chgWData(oldp+24,(vlSelf->tb_matrix__DOT__rxfile),2048);
        bufp->chgWData(oldp+88,(vlSelf->tb_matrix__DOT__tapfile),2048);
        bufp->chgWData(oldp+152,(vlSelf->tb_matrix__DOT__vcdfile),2048);
        bufp->chgIData(oldp+216,(vlSelf->tb_matrix__DOT__mode),32);
        bufp->chgIData(oldp+217,(vlSelf->tb_matrix__DOT__train),32);
        bufp->chgIData(oldp+218,(vlSelf->tb_matrix__DOT__count),32);
        bufp->chgIData(oldp+219,(vlSelf->tb_matrix__DOT__offset),32);
        bufp->chgIData(oldp+220,(vlSelf->tb_matrix__DOT__max_iters),32);
        bufp->chgIData(oldp+221,(vlSelf->tb_matrix__DOT__i),32);
        bufp->chgIData(oldp+222,(vlSelf->tb_matrix__DOT__seed),32);
        bufp->chgBit(oldp+223,((1U & vlSelf->tb_matrix__DOT__train)));
        bufp->chgCData(oldp+224,((3U & vlSelf->tb_matrix__DOT__mode)),2);
        bufp->chgCData(oldp+225,((0xffU & vlSelf->tb_matrix__DOT__max_iters)),8);
        bufp->chgWData(oldp+226,(vlSelf->tb_matrix__DOT__taps
                                 [vlSelf->tb_matrix__DOT__idx]),80);
    }
    if (VL_UNLIKELY((vlSelf->__Vm_traceActivity[3U] 
                     | vlSelf->__Vm_traceActivity[5U]))) {
        bufp->chgBit(oldp+229,(vlSelf->tb_matrix__DOT__dut__DOT__go_tx));
        bufp->chgBit(oldp+230,(vlSelf->tb_matrix__DOT__dut__DOT__go_rx));
        bufp->chgBit(oldp+231,(vlSelf->tb_matrix__DOT__dut__DOT__tap_we));
        bufp->chgCData(oldp+232,(vlSelf->tb_matrix__DOT__dut__DOT__tap_waddr),2);
        bufp->chgWData(oldp+233,(vlSelf->tb_matrix__DOT__dut__DOT__tap_wdata),80);
    }
    if (VL_UNLIKELY(vlSelf->__Vm_traceActivity[4U])) {
        bufp->chgBit(oldp+236,((4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tstate))));
        bufp->chgBit(oldp+237,((4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))));
        bufp->chgIData(oldp+238,(vlSelf->tb_matrix__DOT__flags),32);
        bufp->chgIData(oldp+239,(((0U == (7U & vlSelf->tb_matrix__DOT__flags))
                                   ? vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__bits
                                   : 0U)),32);
        bufp->chgIData(oldp+240,(((0U == (7U & vlSelf->tb_matrix__DOT__flags))
                                   ? vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__errors
                                   : 0U)),32);
        bufp->chgIData(oldp+241,(vlSelf->tb_matrix__DOT__tx_cyc),32);
        bufp->chgIData(oldp+242,(vlSelf->tb_matrix__DOT__rx_cyc),32);
        bufp->chgIData(oldp+243,(vlSelf->tb_matrix__DOT__clip_tx),32);
        bufp->chgIData(oldp+244,(vlSelf->tb_matrix__DOT__clip_rx),32);
        bufp->chgCData(oldp+245,(vlSelf->tb_matrix__DOT__iters),8);
        bufp->chgCData(oldp+246,(vlSelf->tb_matrix__DOT__tap_count),8);
        bufp->chgSData(oldp+247,(vlSelf->tb_matrix__DOT__sync_offset),16);
        bufp->chgWData(oldp+248,(vlSelf->tb_matrix__DOT__tap_rdata),80);
        bufp->chgBit(oldp+251,((0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tstate))));
        bufp->chgSData(oldp+252,(vlSelf->tb_matrix__DOT__dut__DOT__tx_len),16);
        bufp->chgIData(oldp+253,(vlSelf->tb_matrix__DOT__dut__DOT__txr_rdata),32);
        bufp->chgBit(oldp+254,((0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))));
        bufp->chgCData(oldp+255,(vlSelf->tb_matrix__DOT__dut__DOT__tstate),3);
        bufp->chgCData(oldp+256,(vlSelf->tb_matrix__DOT__dut__DOT__rstate),3);
        bufp->chgBit(oldp+257,(vlSelf->tb_matrix__DOT__dut__DOT__idle));
        bufp->chgBit(oldp+258,(vlSelf->tb_matrix__DOT__dut__DOT__tx_tr));
        bufp->chgBit(oldp+259,(vlSelf->tb_matrix__DOT__dut__DOT__rx_tr));
        bufp->chgCData(oldp+260,(vlSelf->tb_matrix__DOT__dut__DOT__tap_bad),4);
        bufp->chgBit(oldp+261,((5U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))));
        bufp->chgCData(oldp+262,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__p),2);
        bufp->chgCData(oldp+263,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__tap),2);
        bufp->chgBit(oldp+264,((6U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state))));
        __Vtemp_1[0U] = (((IData)((((QData)((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gain)) 
                                    << 0x20U) | (QData)((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__inc)))) 
                          << 0x10U) | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__d));
        __Vtemp_1[1U] = (((IData)((((QData)((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gain)) 
                                    << 0x20U) | (QData)((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__inc)))) 
                          >> 0x10U) | ((IData)(((((QData)((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gain)) 
                                                  << 0x20U) 
                                                 | (QData)((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__inc))) 
                                                >> 0x20U)) 
                                       << 0x10U));
        __Vtemp_1[2U] = ((IData)(((((QData)((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gain)) 
                                    << 0x20U) | (QData)((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__inc))) 
                                  >> 0x20U)) >> 0x10U);
        bufp->chgWData(oldp+265,(__Vtemp_1),80);
        bufp->chgBit(oldp+268,(vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__ref_bit_ram__a_we));
        bufp->chgBit(oldp+269,(vlSelf->tb_matrix__DOT__dut__DOT__map_valid));
        bufp->chgCData(oldp+270,(vlSelf->tb_matrix__DOT__dut__DOT__prbs_data),2);
        bufp->chgCData(oldp+271,(vlSelf->tb_matrix__DOT__dut__DOT__ref_rdata),2);
        bufp->chgSData(oldp+272,(vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__idx),12);
        bufp->chgSData(oldp+273,(vlSelf->tb_matrix__DOT__dut__DOT__map_index),12);
        bufp->chgSData(oldp+274,(vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__idx),12);
        bufp->chgQData(oldp+275,(vlSelf->tb_matrix__DOT__dut__DOT__map_data),48);
        bufp->chgBit(oldp+277,(vlSelf->tb_matrix__DOT__dut__DOT__fill_done));
        bufp->chgBit(oldp+278,((3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__state))));
        bufp->chgBit(oldp+279,((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__state))));
        bufp->chgSData(oldp+280,(vlSelf->tb_matrix__DOT__dut__DOT__rx_raddr),14);
        bufp->chgIData(oldp+281,(vlSelf->tb_matrix__DOT__dut__DOT__rx_rdata),32);
        bufp->chgSData(oldp+282,((((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__m) 
                                   << 5U) | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__n))),12);
        bufp->chgQData(oldp+283,((((QData)((IData)(
                                                   (0xfU 
                                                    & (- (IData)(
                                                                 (vlSelf->tb_matrix__DOT__dut__DOT__rx_rdata 
                                                                  >> 0x1fU)))))) 
                                   << 0x2cU) | (((QData)((IData)(
                                                                 (vlSelf->tb_matrix__DOT__dut__DOT__rx_rdata 
                                                                  >> 0x10U))) 
                                                 << 0x1cU) 
                                                | (QData)((IData)(
                                                                  ((0xf00000U 
                                                                    & ((- (IData)(
                                                                                (1U 
                                                                                & (vlSelf->tb_matrix__DOT__dut__DOT__rx_rdata 
                                                                                >> 0xfU)))) 
                                                                       << 0x14U)) 
                                                                   | (0xffff0U 
                                                                      & (vlSelf->tb_matrix__DOT__dut__DOT__rx_rdata 
                                                                         << 4U)))))))),48);
        bufp->chgBit(oldp+285,(vlSelf->tb_matrix__DOT__dut__DOT__fs_done));
        bufp->chgBit(oldp+286,(vlSelf->tb_matrix__DOT__dut__DOT__fs_fail));
        bufp->chgCData(oldp+287,(vlSelf->tb_matrix__DOT__dut__DOT__fs_offset),5);
        bufp->chgSData(oldp+288,(((0xf00U & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__cnt) 
                                             << 8U)) 
                                  | ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__noise)
                                      ? (0x40U | (0x1fU 
                                                  & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__cnt) 
                                                     >> 4U)))
                                      : (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__d)))),12);
        bufp->chgSData(oldp+289,((0x3fffU & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__ptr))),14);
        bufp->chgBit(oldp+290,(vlSelf->tb_matrix__DOT__dut__DOT__synced));
        bufp->chgBit(oldp+291,((7U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state))));
        bufp->chgBit(oldp+292,(vlSelf->tb_matrix__DOT__dut__DOT__est_fail));
        bufp->chgBit(oldp+293,(vlSelf->tb_matrix__DOT__dut__DOT__est_trunc));
        bufp->chgSData(oldp+294,(((0xf00U & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__cnt) 
                                             << 8U)) 
                                  | (0xffU & ((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state))
                                               ? (0x40U 
                                                  | (0x1fU 
                                                     & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__cnt) 
                                                        >> 4U)))
                                               : ((0x1fU 
                                                   & (IData)(vlSelf->tb_matrix__DOT__sync_offset)) 
                                                  + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__d)))))),12);
        bufp->chgCData(oldp+295,(vlSelf->tb_matrix__DOT__dut__DOT__est_count),3);
        bufp->chgBit(oldp+296,(vlSelf->tb_matrix__DOT__dut__DOT__est_start));
        bufp->chgBit(oldp+297,(vlSelf->tb_matrix__DOT__dut__DOT__measured));
        bufp->chgSData(oldp+298,(((IData)(vlSelf->tb_matrix__DOT__dut__DOT__measured)
                                   ? (IData)(vlSelf->tb_matrix__DOT__sync_offset)
                                   : ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__synced)
                                       ? (IData)(vlSelf->tb_matrix__DOT__dut__DOT__fs_offset)
                                       : (IData)(vlSelf->tb_matrix__DOT____Vcellinp__dut__rx_timing)))),16);
        bufp->chgBit(oldp+299,((0xdU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))));
        bufp->chgBit(oldp+300,(vlSelf->tb_matrix__DOT__dut__DOT__cg_fail));
        bufp->chgBit(oldp+301,(((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z_we) 
                                & ((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state)) 
                                   | (8U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))))));
        bufp->chgSData(oldp+302,(((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))
                                   ? (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__xa7)
                                   : (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__i))),12);
        bufp->chgSData(oldp+303,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__o),12);
        bufp->chgQData(oldp+304,(((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))
                                   ? 0ULL : vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z)),48);
        bufp->chgQData(oldp+306,(vlSelf->tb_matrix__DOT__dut__DOT__grid_b),48);
        bufp->chgCData(oldp+308,(vlSelf->tb_matrix__DOT__dut__DOT__cg_rounds),8);
        bufp->chgBit(oldp+309,((4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state))));
        bufp->chgBit(oldp+310,(((3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state)) 
                                & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__t_sv))));
        bufp->chgBit(oldp+311,((4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state))));
        bufp->chgBit(oldp+312,(((3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state)) 
                                & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__r_sv))));
        bufp->chgSData(oldp+313,((((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__row) 
                                   << 5U) | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__col))),12);
        bufp->chgSData(oldp+314,((((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__row) 
                                   << 5U) | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__col))),12);
        bufp->chgQData(oldp+315,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem
                                 [vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt]),48);
        bufp->chgQData(oldp+317,(vlSelf->tb_matrix__DOT__dut__DOT__grid_a),48);
        bufp->chgBit(oldp+319,((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state))));
        bufp->chgBit(oldp+320,(((0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate)) 
                                & (0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__state)))));
        bufp->chgBit(oldp+321,(((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state)) 
                                & (0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__col)))));
        bufp->chgBit(oldp+322,(((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state)) 
                                & (0x1fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__col)))));
        bufp->chgBit(oldp+323,(vlSelf->tb_matrix__DOT__dut__DOT__t_sv));
        bufp->chgBit(oldp+324,((3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state))));
        bufp->chgBit(oldp+325,((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state))));
        bufp->chgBit(oldp+326,(((0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__state)) 
                                & (0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate)))));
        bufp->chgBit(oldp+327,(((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state)) 
                                & (0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__col)))));
        bufp->chgBit(oldp+328,(((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state)) 
                                & (0x1fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__col)))));
        bufp->chgBit(oldp+329,(vlSelf->tb_matrix__DOT__dut__DOT__r_sv));
        bufp->chgBit(oldp+330,((3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state))));
        bufp->chgBit(oldp+331,((0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))));
        bufp->chgBit(oldp+332,(((0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))
                                 ? (2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state))
                                 : (2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state)))));
        bufp->chgBit(oldp+333,((0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__state))));
        bufp->chgBit(oldp+334,(vlSelf->tb_matrix__DOT__dut__DOT__f_ssof));
        bufp->chgBit(oldp+335,(((0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))
                                 ? ((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state)) 
                                    & (0x1fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__col)))
                                 : ((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state)) 
                                    & (0x1fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__col))))));
        bufp->chgBit(oldp+336,((4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__state))));
        bufp->chgBit(oldp+337,(((0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))
                                 ? (3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state))
                                 : (3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state)))));
        bufp->chgBit(oldp+338,(vlSelf->tb_matrix__DOT__dut__DOT__fft_sat));
        bufp->chgSData(oldp+339,(((0xfe0U & (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__j) 
                                              - (IData)(0x10U)) 
                                             << 5U)) 
                                  | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__n))),12);
        bufp->chgBit(oldp+340,((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tstate))));
        bufp->chgBit(oldp+341,((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))));
        bufp->chgBit(oldp+342,((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__state))));
        bufp->chgBit(oldp+343,(((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__state)) 
                                & ((0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__n)) 
                                   & (0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__j))))));
        bufp->chgBit(oldp+344,(((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__state)) 
                                & ((0x1fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__n)) 
                                   & (0x8fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__j))))));
        bufp->chgBit(oldp+345,(vlSelf->tb_matrix__DOT__dut__DOT__q_valid));
        bufp->chgBit(oldp+346,(vlSelf->tb_matrix__DOT__dut__DOT__q_eof));
        bufp->chgBit(oldp+347,(vlSelf->tb_matrix__DOT__dut__DOT__q_clip));
        bufp->chgIData(oldp+348,(vlSelf->tb_matrix__DOT__dut__DOT__q_data),32);
        bufp->chgBit(oldp+349,(vlSelf->tb_matrix__DOT__dut__DOT__tr_valid));
        bufp->chgBit(oldp+350,(vlSelf->tb_matrix__DOT__dut__DOT__tr_done));
        bufp->chgIData(oldp+351,((((IData)(vlSelf->tb_matrix__DOT__dut__DOT__tr_valid) 
                                   & (0U == (0xffU 
                                             & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_train__DOT__t))))
                                   ? 0x2000U : 0U)),32);
        bufp->chgBit(oldp+352,((3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__state))));
        bufp->chgBit(oldp+353,((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__state))));
        bufp->chgCData(oldp+354,(((2U & ((IData)((vlSelf->tb_matrix__DOT__dut__DOT__grid_b 
                                                  >> 0x2fU)) 
                                         << 1U)) | 
                                  (1U & (IData)((vlSelf->tb_matrix__DOT__dut__DOT__grid_b 
                                                 >> 0x17U))))),2);
        bufp->chgBit(oldp+355,((0U == (7U & vlSelf->tb_matrix__DOT__flags))));
        bufp->chgBit(oldp+356,(vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__pending));
        bufp->chgCData(oldp+357,(vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__got),2);
        bufp->chgIData(oldp+358,(vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__bits),32);
        bufp->chgIData(oldp+359,(vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__errors),32);
        bufp->chgCData(oldp+360,(vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__diff),2);
        bufp->chgCData(oldp+361,(vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__wrong),2);
        bufp->chgBit(oldp+362,((0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))));
        bufp->chgSData(oldp+363,(((IData)(vlSelf->tb_matrix__DOT__dut__DOT__rx_tr)
                                   ? 0x1000U : 0U)),16);
        bufp->chgCData(oldp+364,((7U & (IData)(vlSelf->tb_matrix__DOT__tap_count))),3);
        bufp->chgCData(oldp+365,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state),4);
        bufp->chgBit(oldp+366,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__go));
        bufp->chgQData(oldp+367,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__rho),64);
        bufp->chgQData(oldp+369,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__rho0),64);
        bufp->chgQData(oldp+371,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__acc),64);
        bufp->chgBit(oldp+373,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__is_chan));
        bufp->chgBit(oldp+374,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__is_div));
        bufp->chgBit(oldp+375,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__is_pass));
        bufp->chgSData(oldp+376,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__xa7),12);
        bufp->chgSData(oldp+377,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_waddr),12);
        bufp->chgQData(oldp+378,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_wdata),48);
        bufp->chgQData(oldp+380,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__r_q),48);
        bufp->chgQData(oldp+382,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__p_q),48);
        bufp->chgQData(oldp+384,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__q_q),48);
        bufp->chgQData(oldp+386,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__t_q),48);
        bufp->chgQData(oldp+388,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z),48);
        bufp->chgBit(oldp+390,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_we));
        bufp->chgBit(oldp+391,((3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__state))));
        bufp->chgBit(oldp+392,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_sat));
        bufp->chgBit(oldp+393,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z_we));
        bufp->chgBit(oldp+394,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z_sat));
        bufp->chgSData(oldp+395,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__i),12);
        bufp->chgSData(oldp+396,(((4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))
                                   ? (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__xa7)
                                   : (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__i))),12);
        bufp->chgBit(oldp+397,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__run));
        bufp->chgBit(oldp+398,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__v1));
        bufp->chgQData(oldp+399,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__p2),48);
        bufp->chgQData(oldp+401,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__p3),48);
        bufp->chgBit(oldp+403,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__pass_done));
        bufp->chgBit(oldp+404,((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__state))));
        bufp->chgBit(oldp+405,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__div_err));
        bufp->chgIData(oldp+406,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__quot),32);
        bufp->chgQData(oldp+407,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__dot),64);
        bufp->chgBit(oldp+409,((1U & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__is_chan)
                                       ? (3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__state))
                                       : ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__is_pass)
                                           ? (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__pass_done)
                                           : ((~ (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__is_div)) 
                                              | (2U 
                                                 == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__state))))))));
        bufp->chgBit(oldp+410,((((~ (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tx_tr)) 
                                 & (IData)(vlSelf->tb_matrix__DOT__dut__DOT____VdfgTmp_h3de7db6f__0)) 
                                | ((5U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tstate)) 
                                   & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tr_done)))));
        bufp->chgBit(oldp+411,((0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__state))));
        bufp->chgBit(oldp+412,((3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__state))));
        bufp->chgCData(oldp+413,(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__state),2);
        bufp->chgCData(oldp+414,(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__n),5);
        bufp->chgCData(oldp+415,(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__j),8);
        bufp->chgCData(oldp+416,((0xffU & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__j) 
                                           - (IData)(0x10U)))),8);
        bufp->chgBit(oldp+417,((0x8fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__j))));
        bufp->chgBit(oldp+418,((0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__state))));
        bufp->chgCData(oldp+419,(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__state),2);
        bufp->chgCData(oldp+420,(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__m),7);
        bufp->chgCData(oldp+421,(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__n),5);
        bufp->chgSData(oldp+422,(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__ptr),16);
        bufp->chgBit(oldp+423,(((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate)) 
                                & (4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state)))));
        bufp->chgBit(oldp+424,((0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__state))));
        bufp->chgBit(oldp+425,(((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__state)) 
                                & (0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__idx)))));
        bufp->chgBit(oldp+426,(((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__state)) 
                                & (0xfffU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__idx)))));
        bufp->chgCData(oldp+427,(vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__state),2);
        bufp->chgBit(oldp+428,((0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state))));
        bufp->chgCData(oldp+429,((0x1fU & (IData)(vlSelf->tb_matrix__DOT__sync_offset))),5);
        bufp->chgCData(oldp+430,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state),3);
        bufp->chgSData(oldp+431,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__cnt),10);
        bufp->chgCData(oldp+432,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__scan),5);
        bufp->chgQData(oldp+433,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__thr),43);
        bufp->chgCData(oldp+435,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_d[0]),5);
        bufp->chgCData(oldp+436,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_d[1]),5);
        bufp->chgCData(oldp+437,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_d[2]),5);
        bufp->chgCData(oldp+438,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_d[3]),5);
        bufp->chgQData(oldp+439,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_e[0]),36);
        bufp->chgQData(oldp+441,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_e[1]),36);
        bufp->chgQData(oldp+443,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_e[2]),36);
        bufp->chgQData(oldp+445,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_e[3]),36);
        bufp->chgIData(oldp+447,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__inc),32);
        bufp->chgBit(oldp+448,(((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT____VdfgTmp_h354d62a4__0) 
                                | ((3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state)) 
                                   | (5U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state))))));
        bufp->chgSData(oldp+449,(((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state))
                                   ? 0x200U : 0x10U)),10);
        bufp->chgBit(oldp+450,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__issue));
        bufp->chgCData(oldp+451,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__d),5);
        bufp->chgCData(oldp+452,((0xffU & ((0x1fU & (IData)(vlSelf->tb_matrix__DOT__sync_offset)) 
                                           + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__d)))),8);
        bufp->chgCData(oldp+453,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__v),4);
        bufp->chgCData(oldp+454,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__first),4);
        bufp->chgCData(oldp+455,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__last),4);
        bufp->chgIData(oldp+456,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__z2),32);
        bufp->chgIData(oldp+457,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__z3),32);
        bufp->chgIData(oldp+458,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__z4),32);
        bufp->chgIData(oldp+459,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__z5),32);
        bufp->chgIData(oldp+460,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__c),18);
        bufp->chgIData(oldp+461,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__s),18);
        bufp->chgBit(oldp+462,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_valid));
        bufp->chgQData(oldp+463,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_re),64);
        bufp->chgQData(oldp+465,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_im),64);
        bufp->chgQData(oldp+467,((0x7ffffffffffULL 
                                  & (3ULL * (0x1ffffffffffULL 
                                             & vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_re)))),43);
        bufp->chgBit(oldp+469,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__hit));
        bufp->chgCData(oldp+470,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__lo_a),2);
        bufp->chgCData(oldp+471,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__lo_b),2);
        bufp->chgCData(oldp+472,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__weak),2);
        bufp->chgBit(oldp+473,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__ang_done));
        bufp->chgIData(oldp+474,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__angle),32);
        bufp->chgQData(oldp+475,((0x7fffffffffULL & 
                                  (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__u 
                                   >> 0x14U))),39);
        bufp->chgBit(oldp+477,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__back));
        bufp->chgBit(oldp+478,(((0x1fffffffffc0000ULL 
                                 & (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__u 
                                    >> 2U)) < (0x1ffffffffffffffULL 
                                               & (0x62ceULL 
                                                  * vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__thr)))));
        bufp->chgIData(oldp+479,(((IData)(0x80U) + vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__angle)),32);
        bufp->chgQData(oldp+480,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gi),45);
        bufp->chgQData(oldp+482,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gq),45);
        bufp->chgBit(oldp+484,(((vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gi 
                                 != (((QData)((IData)(
                                                      (0x1fffffffU 
                                                       & (- (IData)(
                                                                    (1U 
                                                                     & (IData)(
                                                                               (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gi 
                                                                                >> 0xfU)))))))) 
                                      << 0x10U) | (QData)((IData)(
                                                                  (0xffffU 
                                                                   & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gi)))))) 
                                | (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gq 
                                   != (((QData)((IData)(
                                                        (0x1fffffffU 
                                                         & (- (IData)(
                                                                      (1U 
                                                                       & (IData)(
                                                                                (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gq 
                                                                                >> 0xfU)))))))) 
                                        << 0x10U) | (QData)((IData)(
                                                                    (0xffffU 
                                                                     & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gq)))))))));
        bufp->chgIData(oldp+485,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gain),32);
        bufp->chgIData(oldp+486,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__n),32);
        bufp->chgBit(oldp+487,(((4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__state)) 
                                & (0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt)))));
        bufp->chgBit(oldp+488,(((4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__state)) 
                                & (0x1fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt)))));
        bufp->chgCData(oldp+489,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__state),3);
        bufp->chgCData(oldp+490,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt),5);
        bufp->chgCData(oldp+491,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__stage),3);
        bufp->chgBit(oldp+492,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__scaling));
        bufp->chgBit(oldp+493,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__inv));
        bufp->chgQData(oldp+494,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[0]),48);
        bufp->chgQData(oldp+496,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[1]),48);
        bufp->chgQData(oldp+498,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[2]),48);
        bufp->chgQData(oldp+500,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[3]),48);
        bufp->chgQData(oldp+502,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[4]),48);
        bufp->chgQData(oldp+504,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[5]),48);
        bufp->chgQData(oldp+506,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[6]),48);
        bufp->chgQData(oldp+508,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[7]),48);
        bufp->chgQData(oldp+510,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[8]),48);
        bufp->chgQData(oldp+512,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[9]),48);
        bufp->chgQData(oldp+514,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[10]),48);
        bufp->chgQData(oldp+516,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[11]),48);
        bufp->chgQData(oldp+518,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[12]),48);
        bufp->chgQData(oldp+520,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[13]),48);
        bufp->chgQData(oldp+522,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[14]),48);
        bufp->chgQData(oldp+524,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[15]),48);
        bufp->chgQData(oldp+526,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[16]),48);
        bufp->chgQData(oldp+528,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[17]),48);
        bufp->chgQData(oldp+530,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[18]),48);
        bufp->chgQData(oldp+532,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[19]),48);
        bufp->chgQData(oldp+534,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[20]),48);
        bufp->chgQData(oldp+536,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[21]),48);
        bufp->chgQData(oldp+538,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[22]),48);
        bufp->chgQData(oldp+540,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[23]),48);
        bufp->chgQData(oldp+542,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[24]),48);
        bufp->chgQData(oldp+544,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[25]),48);
        bufp->chgQData(oldp+546,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[26]),48);
        bufp->chgQData(oldp+548,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[27]),48);
        bufp->chgQData(oldp+550,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[28]),48);
        bufp->chgQData(oldp+552,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[29]),48);
        bufp->chgQData(oldp+554,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[30]),48);
        bufp->chgQData(oldp+556,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[31]),48);
        bufp->chgIData(oldp+558,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__bitrev__Vstatic__i),32);
        bufp->chgQData(oldp+559,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q),48);
        bufp->chgBit(oldp+561,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__half));
        bufp->chgBit(oldp+562,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__rest));
        bufp->chgCData(oldp+563,((0x1fU & ((IData)(1U) 
                                           << (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__stage)))),5);
        bufp->chgCData(oldp+564,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__pos),5);
        bufp->chgCData(oldp+565,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ia),5);
        bufp->chgCData(oldp+566,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ib),5);
        bufp->chgCData(oldp+567,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__k),4);
        bufp->chgIData(oldp+568,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cos_k),18);
        bufp->chgIData(oldp+569,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__sin_k),18);
        bufp->chgIData(oldp+570,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ar),24);
        bufp->chgIData(oldp+571,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ai),24);
        bufp->chgIData(oldp+572,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__br),24);
        bufp->chgIData(oldp+573,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__bi),24);
        bufp->chgIData(oldp+574,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__wr),18);
        bufp->chgIData(oldp+575,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__wi),18);
        bufp->chgQData(oldp+576,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__p_rr),42);
        bufp->chgQData(oldp+578,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__p_ii),42);
        bufp->chgQData(oldp+580,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__p_ri),42);
        bufp->chgQData(oldp+582,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__p_ir),42);
        bufp->chgIData(oldp+584,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__tr),25);
        bufp->chgIData(oldp+585,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ti),25);
        bufp->chgIData(oldp+586,((0xffffffU & vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__tr)),24);
        bufp->chgIData(oldp+587,((0xffffffU & vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ti)),24);
        bufp->chgBit(oldp+588,((2U > (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__stage))));
        bufp->chgIData(oldp+589,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__xr),25);
        bufp->chgIData(oldp+590,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__xi),25);
        bufp->chgIData(oldp+591,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__yr),25);
        bufp->chgIData(oldp+592,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__yi),25);
        bufp->chgBit(oldp+593,((0x1fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt))));
        bufp->chgBit(oldp+594,((0xfU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt))));
        bufp->chgCData(oldp+595,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__widx),5);
        bufp->chgBit(oldp+596,((0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state))));
        bufp->chgBit(oldp+597,(vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__busy));
        bufp->chgBit(oldp+598,(vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__done));
        bufp->chgBit(oldp+599,(((IData)(vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__ref_bit_ram__a_we) 
                                & (0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__idx)))));
        bufp->chgBit(oldp+600,(((IData)(vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__ref_bit_ram__a_we) 
                                & (0xfffU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__idx)))));
        bufp->chgIData(oldp+601,(vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__s),32);
        bufp->chgIData(oldp+602,(vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__s1),32);
        bufp->chgBit(oldp+603,(vlSelf->tb_matrix__DOT__dut__DOT__u_quant__DOT__m_sof));
        bufp->chgIData(oldp+604,(vlSelf->tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__Vstatic__r),21);
        bufp->chgIData(oldp+605,(vlSelf->tb_matrix__DOT__dut__DOT__u_quant__DOT__i),17);
        bufp->chgIData(oldp+606,(vlSelf->tb_matrix__DOT__dut__DOT__u_quant__DOT__q),17);
        bufp->chgBit(oldp+607,(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__busy));
        bufp->chgBit(oldp+608,(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__run));
        bufp->chgBit(oldp+609,(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__noise));
        bufp->chgCData(oldp+610,(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__d),5);
        bufp->chgSData(oldp+611,(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__cnt),10);
        bufp->chgBit(oldp+612,(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__v1));
        bufp->chgBit(oldp+613,(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__v2));
        bufp->chgIData(oldp+614,(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__ii),31);
        bufp->chgIData(oldp+615,(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__qq),31);
        bufp->chgQData(oldp+616,(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__acc),41);
        bufp->chgQData(oldp+618,(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__thr),43);
        bufp->chgSData(oldp+620,((0xffffU & vlSelf->tb_matrix__DOT__dut__DOT__rx_rdata)),16);
        bufp->chgSData(oldp+621,((vlSelf->tb_matrix__DOT__dut__DOT__rx_rdata 
                                  >> 0x10U)),16);
        bufp->chgSData(oldp+622,(((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__noise)
                                   ? 0x200U : 0x10U)),10);
        bufp->chgBit(oldp+623,(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__issue));
        bufp->chgBit(oldp+624,(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__summed));
        bufp->chgBit(oldp+625,(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__hit));
        bufp->chgBit(oldp+626,(((IData)(vlSelf->tb_matrix__DOT__dut__DOT____VdfgTmp_h3de7db6f__0) 
                                & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tx_tr))));
        bufp->chgBit(oldp+627,(((IData)(vlSelf->tb_matrix__DOT__dut__DOT__tr_done) 
                                | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tr_valid))));
        bufp->chgBit(oldp+628,(((IData)(vlSelf->tb_matrix__DOT__dut__DOT__tr_valid) 
                                & (0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_train__DOT__t)))));
        bufp->chgBit(oldp+629,(((IData)(vlSelf->tb_matrix__DOT__dut__DOT__tr_valid) 
                                & (0xfffU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_train__DOT__t)))));
        bufp->chgSData(oldp+630,(vlSelf->tb_matrix__DOT__dut__DOT__u_train__DOT__t),12);
    }
    bufp->chgBit(oldp+631,(vlSelf->tb_matrix__DOT__clk));
    bufp->chgIData(oldp+632,(vlSelf->tb_matrix__DOT____Vcellinp__dut__rxw_wdata),32);
    bufp->chgBit(oldp+633,(vlSelf->tb_matrix__DOT__dut__DOT__rx_csi_bad));
    bufp->chgBit(oldp+634,(vlSelf->tb_matrix__DOT__dut__DOT__rx_bad));
    bufp->chgBit(oldp+635,((((IData)(vlSelf->tb_matrix__DOT__dut__DOT____VdfgTmp_h4ccaf9d3__0) 
                             & ((0xffffU != (IData)(vlSelf->tb_matrix__DOT____Vcellinp__dut__rx_timing)) 
                                & (2U != (3U & vlSelf->tb_matrix__DOT__mode)))) 
                            | (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__synced) 
                                & (2U != (3U & vlSelf->tb_matrix__DOT__mode))) 
                               | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__measured)))));
    bufp->chgBit(oldp+636,((((IData)(vlSelf->tb_matrix__DOT__dut__DOT____VdfgTmp_h1b1d9674__0) 
                             & (0U == (3U & vlSelf->tb_matrix__DOT__mode))) 
                            | ((5U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate)) 
                               & ((~ (IData)(vlSelf->tb_matrix__DOT__dut__DOT__cg_fail)) 
                                  & (0xdU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state)))))));
    bufp->chgBit(oldp+637,(((IData)(vlSelf->tb_matrix__DOT__dut__DOT____VdfgTmp_h1b1d9674__0) 
                            & (0U != (3U & vlSelf->tb_matrix__DOT__mode)))));
    bufp->chgSData(oldp+638,((0xffffU & (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__measured)
                                           ? (IData)(vlSelf->tb_matrix__DOT__sync_offset)
                                           : ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__synced)
                                               ? (IData)(vlSelf->tb_matrix__DOT__dut__DOT__fs_offset)
                                               : (IData)(vlSelf->tb_matrix__DOT____Vcellinp__dut__rx_timing))) 
                                         + ((1U & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__measured) 
                                                   | ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__synced) 
                                                      | vlSelf->tb_matrix__DOT__train)))
                                             ? 0x1000U
                                             : 0U)))),16);
    bufp->chgBit(oldp+639,(vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__u_sync__start));
}

void Vtb_matrix___024root__trace_cleanup(void* voidSelf, VerilatedFst* /*unused*/) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root__trace_cleanup\n"); );
    // Init
    Vtb_matrix___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_matrix___024root*>(voidSelf);
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    // Body
    vlSymsp->__Vm_activity = false;
    vlSymsp->TOP.__Vm_traceActivity[0U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[1U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[2U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[3U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[4U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[5U] = 0U;
}
