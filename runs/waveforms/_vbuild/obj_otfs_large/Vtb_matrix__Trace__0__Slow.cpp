// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals
#include "verilated_fst_c.h"
#include "Vtb_matrix__Syms.h"


VL_ATTR_COLD void Vtb_matrix___024root__trace_init_sub__TOP__0(Vtb_matrix___024root* vlSelf, VerilatedFst* tracep) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root__trace_init_sub__TOP__0\n"); );
    // Init
    const int c = vlSymsp->__Vm_baseCode;
    // Body
    tracep->pushPrefix("tb_matrix", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+641,0,"M",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+642,0,"N",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+643,0,"CP",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+644,0,"MN",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+645,0,"LRX",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+646,0,"AW",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+632,0,"clk",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+5,0,"rst",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+6,0,"tx_start",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+7,0,"rx_start",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+8,0,"rx_we",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+9,0,"csi_we",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+10,0,"addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 13,0);
    tracep->declBus(c+11,0,"idx",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+12,0,"raddr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->pushPrefix("taps", VerilatedTracePrefixType::ARRAY_UNPACKED);
    for (int i = 0; i < 4; ++i) {
        tracep->declArray(c+13+i*3,0,"",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, true,(i+0), 79,0);
    }
    tracep->popPrefix();
    tracep->declArray(c+25,0,"rxfile",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2047,0);
    tracep->declArray(c+89,0,"tapfile",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2047,0);
    tracep->declArray(c+153,0,"vcdfile",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2047,0);
    tracep->declBus(c+217,0,"mode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INTEGER, false,-1, 31,0);
    tracep->declBus(c+218,0,"train",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INTEGER, false,-1, 31,0);
    tracep->declBus(c+219,0,"count",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INTEGER, false,-1, 31,0);
    tracep->declBus(c+220,0,"offset",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INTEGER, false,-1, 31,0);
    tracep->declBus(c+221,0,"max_iters",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INTEGER, false,-1, 31,0);
    tracep->declBus(c+222,0,"i",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INTEGER, false,-1, 31,0);
    tracep->declBus(c+223,0,"seed",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INTEGER, false,-1, 31,0);
    tracep->declBit(c+237,0,"tx_done",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+238,0,"rx_done",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+239,0,"flags",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+240,0,"checked",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+241,0,"bit_errors",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+242,0,"tx_cyc",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+243,0,"rx_cyc",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+244,0,"clip_tx",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+245,0,"clip_rx",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+246,0,"iters",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+247,0,"tap_count",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+248,0,"sync_offset",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->declArray(c+249,0,"tap_rdata",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 79,0);
    tracep->pushPrefix("dut", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+641,0,"M",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+642,0,"N",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+643,0,"LCP",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+647,0,"TRAIN_EN",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+632,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+5,0,"rst",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+648,0,"core_abort",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+6,0,"tx_start",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+223,0,"tx_seed",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+224,0,"tx_train",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+252,0,"tx_busy",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+237,0,"tx_done",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+253,0,"tx_len",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->declBus(c+649,0,"txr_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 13,0);
    tracep->declBus(c+254,0,"txr_rdata",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+8,0,"rxw_we",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+10,0,"rxw_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 13,0);
    tracep->declBus(c+633,0,"rxw_wdata",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+7,0,"rx_start",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+225,0,"rx_mode",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+1,0,"rx_timing",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->declBit(c+224,0,"rx_train",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+226,0,"rx_max_iters",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+650,0,"rx_lambda_q16",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+255,0,"rx_busy",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+238,0,"rx_done",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+9,0,"csi_we",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+11,0,"csi_idx",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declArray(c+227,0,"csi_wdata",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 79,0);
    tracep->declBus(c+2,0,"csi_count",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+12,0,"tap_raddr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declArray(c+249,0,"tap_rdata",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 79,0);
    tracep->declBus(c+247,0,"tap_count",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+240,0,"bits_checked",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+241,0,"bit_errors",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+242,0,"tx_cycles",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+243,0,"rx_cycles",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+244,0,"clip_tx",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+245,0,"clip_rx",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+239,0,"flags",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+246,0,"cg_iters",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+248,0,"sync_offset",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->declBit(c+648,0,"inject_err",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+644,0,"MN",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+651,0,"LDATA",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+644,0,"TLEN",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+652,0,"LTX",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+645,0,"LRX",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+653,0,"GW",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+654,0,"T_IDLE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+655,0,"T_FILL",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+656,0,"T_XFORM",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+657,0,"T_SEND",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+658,0,"T_DONE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+659,0,"T_TRAIN",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+654,0,"R_IDLE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+655,0,"R_CP",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+656,0,"R_XFORM",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+657,0,"R_DECIDE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+658,0,"R_DONE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+659,0,"R_SOLVE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+660,0,"R_SYNC",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+661,0,"R_EST",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+256,0,"tstate",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+257,0,"rstate",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+5,0,"clr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+258,0,"idle",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+230,0,"go_tx",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+231,0,"go_rx",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+3,0,"self_sync",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+4,0,"rx_sync_bad",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+259,0,"tx_tr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+260,0,"rx_tr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+261,0,"tap_bad",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBit(c+634,0,"rx_csi_bad",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+635,0,"rx_bad",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+262,0,"solving",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+263,0,"cg_tap",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+264,0,"est_waddr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBit(c+265,0,"est_we",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+266,0,"est_wdata",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 79,0);
    tracep->declBit(c+232,0,"tap_we",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+233,0,"tap_waddr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declArray(c+234,0,"tap_wdata",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 79,0);
    tracep->declBit(c+269,0,"prbs_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+662,0,"prbs_ready",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+270,0,"map_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+271,0,"prbs_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+272,0,"ref_rdata",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+273,0,"prbs_index",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+274,0,"map_index",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+275,0,"ref_raddr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+276,0,"map_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+278,0,"fill_done",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+279,0,"cpr_done",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+280,0,"cpr_we",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+281,0,"rx_raddr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 13,0);
    tracep->declBus(c+282,0,"rx_rdata",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+283,0,"cpr_waddr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+284,0,"cpr_wdata",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+286,0,"fs_done",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+287,0,"fs_fail",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+288,0,"fs_offset",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+289,0,"fs_raddr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+290,0,"cpr_raddr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 13,0);
    tracep->declBit(c+291,0,"synced",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+292,0,"est_done",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+293,0,"est_fail",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+294,0,"est_trunc",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+295,0,"est_raddr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+296,0,"est_count",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+297,0,"est_start",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+298,0,"measured",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+636,0,"cpr_start",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+299,0,"cpr_base",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->declBit(c+300,0,"cg_done",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+301,0,"cg_fail",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+302,0,"cg_we",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+303,0,"cg_raddr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+304,0,"cg_waddr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+305,0,"cg_wdata",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declQuad(c+307,0,"grid_b",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBus(c+309,0,"cg_rounds",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBit(c+637,0,"r_start",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+310,0,"t_done",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+311,0,"t_we",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+312,0,"r_done",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+313,0,"r_we",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+314,0,"t_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+315,0,"r_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+316,0,"t_wdata",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declQuad(c+316,0,"r_wdata",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declQuad(c+318,0,"grid_a",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+663,0,"t_inv",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+320,0,"t_mv",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+321,0,"t_mr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+322,0,"t_msof",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+323,0,"t_meof",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+324,0,"t_sv",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+325,0,"t_sr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+664,0,"r_inv",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+326,0,"r_mv",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+327,0,"r_mr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+328,0,"r_msof",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+329,0,"r_meof",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+330,0,"r_sv",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+331,0,"r_sr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+318,0,"t_md",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declQuad(c+316,0,"t_sd",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declQuad(c+318,0,"r_md",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declQuad(c+316,0,"r_sd",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+332,0,"f_inv",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+333,0,"f_sv",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+334,0,"f_sr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+335,0,"f_ssof",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+336,0,"f_seof",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+337,0,"f_mv",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+338,0,"f_mr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+339,0,"fft_sat",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+318,0,"f_sd",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declQuad(c+316,0,"f_md",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBus(c+340,0,"cp_raddr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+275,0,"dm_raddr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBit(c+341,0,"filling",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+342,0,"removing",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+343,0,"cp_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+662,0,"cp_ready",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+344,0,"cp_sof",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+345,0,"cp_eof",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+346,0,"q_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+347,0,"q_eof",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+348,0,"q_clip",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+307,0,"cp_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBus(c+349,0,"q_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+350,0,"tr_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+351,0,"tr_done",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+352,0,"tr_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+353,0,"dm_done",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+354,0,"dm_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+662,0,"dm_ready",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+355,0,"dm_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+275,0,"dm_index",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->pushPrefix("u_arb", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBit(c+255,0,"sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+663,0,"c0_inverse",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+320,0,"c0_m_valid",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+321,0,"c0_m_ready",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+318,0,"c0_m_data",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+322,0,"c0_m_sof",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+323,0,"c0_m_eof",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+324,0,"c0_s_valid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+325,0,"c0_s_ready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+316,0,"c0_s_data",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+664,0,"c1_inverse",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+326,0,"c1_m_valid",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+327,0,"c1_m_ready",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+318,0,"c1_m_data",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+328,0,"c1_m_sof",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+329,0,"c1_m_eof",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+330,0,"c1_s_valid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+331,0,"c1_s_ready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+316,0,"c1_s_data",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+332,0,"f_inverse",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+333,0,"f_s_valid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+334,0,"f_s_ready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+318,0,"f_s_data",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+335,0,"f_s_sof",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+336,0,"f_s_eof",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+337,0,"f_m_valid",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+338,0,"f_m_ready",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+316,0,"f_m_data",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->popPrefix();
    tracep->pushPrefix("u_ber", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+644,0,"MN",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+632,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+5,0,"rst",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+230,0,"clear",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+354,0,"s_valid",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+662,0,"s_ready",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+355,0,"s_data",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+275,0,"s_index",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+275,0,"ref_raddr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+272,0,"ref_rdata",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBit(c+648,0,"inject_err",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+356,0,"frame_ok",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+240,0,"bits_checked",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+241,0,"bit_errors",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+357,0,"pending",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+358,0,"got",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+359,0,"bits",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+360,0,"errors",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+361,0,"diff",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+362,0,"wrong",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->popPrefix();
    tracep->pushPrefix("u_cg", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+641,0,"M",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+642,0,"N",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+643,0,"LCP",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+632,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+5,0,"rst",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+638,0,"start",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+363,0,"busy",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+300,0,"done",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+364,0,"data_start",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->declBus(c+650,0,"lambda",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+226,0,"max_iters",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+365,0,"tap_count",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+263,0,"tap_raddr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declArray(c+249,0,"tap_rdata",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 79,0);
    tracep->declBus(c+303,0,"g_raddr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+307,0,"g_rdata",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+302,0,"g_we",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+304,0,"g_waddr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+305,0,"g_wdata",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBus(c+309,0,"iters",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBit(c+301,0,"fail",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+644,0,"MN",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+653,0,"GW",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+665,0,"IDLE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBus(c+666,0,"B",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBus(c+667,0,"INIT",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBus(c+668,0,"RHO0",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBus(c+669,0,"FWD",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBus(c+670,0,"ADJ",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBus(c+671,0,"LAM",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBus(c+672,0,"DIVA",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBus(c+673,0,"UPU",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBus(c+674,0,"UPR",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBus(c+675,0,"TEST",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBus(c+676,0,"DIVB",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBus(c+677,0,"UPP",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBus(c+678,0,"DONE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBus(c+366,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBit(c+367,0,"go",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+368,0,"rho",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 63,0);
    tracep->declQuad(c+370,0,"rho0",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 63,0);
    tracep->declQuad(c+372,0,"acc",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 63,0);
    tracep->declBit(c+374,0,"is_chan",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+375,0,"is_div",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+376,0,"is_pass",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+377,0,"ch_raddr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+378,0,"ch_waddr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+379,0,"ch_wdata",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declQuad(c+381,0,"r_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declQuad(c+383,0,"p_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declQuad(c+385,0,"q_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declQuad(c+387,0,"t_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declQuad(c+389,0,"z",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+391,0,"ch_we",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+392,0,"ch_done",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+393,0,"ch_sat",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+394,0,"z_we",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+395,0,"z_sat",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+396,0,"i",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+304,0,"o",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+397,0,"p_raddr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBit(c+398,0,"run",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+399,0,"v1",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+400,0,"p2",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declQuad(c+402,0,"p3",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+404,0,"pass_done",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+405,0,"div_done",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+406,0,"div_err",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+407,0,"quot",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declQuad(c+408,0,"dot",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 63,0);
    tracep->declBit(c+410,0,"step_done",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("u_cp", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+641,0,"M",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+642,0,"N",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+643,0,"LCP",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+632,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+5,0,"rst",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+411,0,"start",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+412,0,"busy",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+413,0,"done",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+340,0,"g_raddr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+307,0,"g_rdata",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+343,0,"m_valid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+662,0,"m_ready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+307,0,"m_data",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+344,0,"m_sof",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+345,0,"m_eof",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+679,0,"JW",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+680,0,"IDLE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+681,0,"ADDR",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+682,0,"SEND",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+683,0,"DONE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+414,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+415,0,"n",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+416,0,"j",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+417,0,"shifted",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBit(c+418,0,"last_j",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("u_cpr", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+641,0,"M",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+642,0,"N",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+643,0,"LCP",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+646,0,"AW",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+632,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+5,0,"rst",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+636,0,"start",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+419,0,"busy",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+279,0,"done",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+639,0,"data_start",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->declBus(c+290,0,"r_raddr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 13,0);
    tracep->declBus(c+282,0,"r_rdata",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+280,0,"g_we",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+283,0,"g_waddr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+284,0,"g_wdata",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBus(c+680,0,"IDLE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+681,0,"READ",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+682,0,"WRITE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+683,0,"DONE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+420,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+421,0,"m",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 6,0);
    tracep->declBus(c+422,0,"n",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+423,0,"ptr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->popPrefix();
    tracep->pushPrefix("u_demap", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+644,0,"MN",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+632,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+5,0,"rst",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+424,0,"start",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+425,0,"busy",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+353,0,"done",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+275,0,"g_raddr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+307,0,"g_rdata",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+354,0,"m_valid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+662,0,"m_ready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+355,0,"m_data",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+275,0,"m_index",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBit(c+426,0,"m_sof",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+427,0,"m_eof",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+680,0,"IDLE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+681,0,"ADDR",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+682,0,"SEND",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+683,0,"DONE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+428,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+275,0,"idx",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->popPrefix();
    tracep->pushPrefix("u_est", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+643,0,"LCP",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+632,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+5,0,"rst",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+297,0,"start",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+429,0,"busy",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+292,0,"done",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+430,0,"offset",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+295,0,"r_raddr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+282,0,"r_rdata",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+265,0,"tap_we",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+264,0,"tap_waddr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declArray(c+266,0,"tap_wdata",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 79,0);
    tracep->declBus(c+296,0,"tap_count",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+294,0,"truncated",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+293,0,"fail",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+654,0,"IDLE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+655,0,"NOISE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+656,0,"ENERGY",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+657,0,"CORR",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+658,0,"ANGLE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+659,0,"GAIN",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+660,0,"WRITE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+661,0,"DONE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+431,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+432,0,"cnt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 9,0);
    tracep->declBus(c+433,0,"scan",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+264,0,"tap",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declQuad(c+434,0,"thr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 42,0);
    tracep->pushPrefix("path_d", VerilatedTracePrefixType::ARRAY_UNPACKED);
    for (int i = 0; i < 4; ++i) {
        tracep->declBus(c+436+i*1,0,"",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, true,(i+0), 4,0);
    }
    tracep->popPrefix();
    tracep->pushPrefix("path_e", VerilatedTracePrefixType::ARRAY_UNPACKED);
    for (int i = 0; i < 4; ++i) {
        tracep->declQuad(c+440+i*2,0,"",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, true,(i+0), 35,0);
    }
    tracep->popPrefix();
    tracep->declBus(c+448,0,"inc",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+449,0,"summing",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+450,0,"len",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 9,0);
    tracep->declBit(c+451,0,"issue",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+452,0,"d",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+453,0,"pos",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+454,0,"v",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBus(c+455,0,"first",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBus(c+456,0,"last",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBus(c+457,0,"z2",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+458,0,"z3",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+459,0,"z4",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+460,0,"z5",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+461,0,"c",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 17,0);
    tracep->declBus(c+462,0,"s",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 17,0);
    tracep->declBit(c+463,0,"m_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+464,0,"m_re",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 63,0);
    tracep->declQuad(c+466,0,"m_im",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 63,0);
    tracep->declQuad(c+468,0,"w3",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 42,0);
    tracep->declBit(c+470,0,"hit",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+471,0,"lo_a",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+472,0,"lo_b",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+473,0,"weak",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBit(c+474,0,"ang_done",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+475,0,"angle",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declQuad(c+476,0,"mag",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 38,0);
    tracep->declBit(c+478,0,"back",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+479,0,"weak_c",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+480,0,"ang_r",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declQuad(c+481,0,"gi",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 44,0);
    tracep->declQuad(c+483,0,"gq",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 44,0);
    tracep->declBit(c+485,0,"big",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+486,0,"gain",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+487,0,"n",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INTEGER, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("u_fft", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+642,0,"N",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+632,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+5,0,"rst",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+332,0,"inverse",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+333,0,"s_valid",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+334,0,"s_ready",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+318,0,"s_data",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+335,0,"s_sof",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+336,0,"s_eof",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+337,0,"m_valid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+338,0,"m_ready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+316,0,"m_data",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+488,0,"m_sof",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+489,0,"m_eof",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+339,0,"sat_pulse",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+684,0,"L",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+654,0,"LOAD",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+655,0,"RD",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+656,0,"MUL",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+657,0,"ADD",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+658,0,"OUT",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+490,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+491,0,"cnt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+492,0,"stage",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+493,0,"scaling",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+494,0,"inv",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->pushPrefix("mem", VerilatedTracePrefixType::ARRAY_UNPACKED);
    for (int i = 0; i < 32; ++i) {
        tracep->declQuad(c+495+i*2,0,"",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, true,(i+0), 47,0);
    }
    tracep->popPrefix();
    tracep->declBus(c+559,0,"bitrev__Vstatic__i",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INTEGER, false,-1, 31,0);
    tracep->declQuad(c+560,0,"rs__Vstatic__q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+562,0,"rs__Vstatic__half",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+563,0,"rs__Vstatic__rest",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+564,0,"half",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+565,0,"pos",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+566,0,"ia",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+567,0,"ib",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+568,0,"k",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBus(c+569,0,"cos_k",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 17,0);
    tracep->declBus(c+570,0,"sin_k",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 17,0);
    tracep->declBus(c+571,0,"ar",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 23,0);
    tracep->declBus(c+572,0,"ai",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 23,0);
    tracep->declBus(c+573,0,"br",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 23,0);
    tracep->declBus(c+574,0,"bi",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 23,0);
    tracep->declBus(c+575,0,"wr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 17,0);
    tracep->declBus(c+576,0,"wi",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 17,0);
    tracep->declQuad(c+577,0,"p_rr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 41,0);
    tracep->declQuad(c+579,0,"p_ii",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 41,0);
    tracep->declQuad(c+581,0,"p_ri",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 41,0);
    tracep->declQuad(c+583,0,"p_ir",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 41,0);
    tracep->declBus(c+585,0,"tr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 24,0);
    tracep->declBus(c+586,0,"ti",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 24,0);
    tracep->declBus(c+587,0,"trv",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 23,0);
    tracep->declBus(c+588,0,"tiv",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 23,0);
    tracep->declBit(c+589,0,"shift",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+590,0,"xr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 24,0);
    tracep->declBus(c+591,0,"xi",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 24,0);
    tracep->declBus(c+592,0,"yr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 24,0);
    tracep->declBus(c+593,0,"yi",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 24,0);
    tracep->declBit(c+594,0,"last_word",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+595,0,"last_bfly",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+596,0,"widx",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->popPrefix();
    tracep->pushPrefix("u_map", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+644,0,"MN",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+632,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+5,0,"rst",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+269,0,"s_valid",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+662,0,"s_ready",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+271,0,"s_data",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+273,0,"s_index",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBit(c+270,0,"m_valid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+662,0,"m_ready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+276,0,"m_data",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBus(c+274,0,"m_index",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->popPrefix();
    tracep->pushPrefix("u_otfs_rx", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+641,0,"M",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+642,0,"N",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+632,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+5,0,"rst",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+637,0,"start",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+597,0,"busy",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+312,0,"done",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+313,0,"g_we",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+315,0,"g_addr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+316,0,"g_wdata",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declQuad(c+318,0,"g_rdata",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+664,0,"inverse",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+326,0,"m_valid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+327,0,"m_ready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+318,0,"m_data",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+328,0,"m_sof",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+329,0,"m_eof",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+330,0,"s_valid",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+331,0,"s_ready",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+316,0,"s_data",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->popPrefix();
    tracep->pushPrefix("u_perf", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBit(c+632,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+5,0,"rst",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+230,0,"clear",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+252,0,"tx_busy",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+255,0,"rx_busy",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+348,0,"quant_clip",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+339,0,"fft_sat",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+242,0,"tx_cycles",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+243,0,"rx_cycles",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+244,0,"clip_tx",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+245,0,"clip_rx",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("u_prbs", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+641,0,"M",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+642,0,"N",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+632,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+5,0,"rst",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+230,0,"start",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+223,0,"seed",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+598,0,"busy",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+599,0,"done",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+269,0,"m_valid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+662,0,"m_ready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+271,0,"m_data",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBit(c+600,0,"m_sof",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+601,0,"m_eof",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+273,0,"m_index",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+644,0,"MN",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+602,0,"s",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+273,0,"idx",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+603,0,"s1",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("u_quant", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBit(c+632,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+5,0,"rst",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+343,0,"s_valid",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+662,0,"s_ready",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+307,0,"s_data",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+344,0,"s_sof",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+345,0,"s_eof",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+346,0,"m_valid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+662,0,"m_ready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+349,0,"m_data",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+604,0,"m_sof",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+347,0,"m_eof",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+348,0,"clip_pulse",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+605,0,"q16__Vstatic__r",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 20,0);
    tracep->declBus(c+606,0,"i",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 16,0);
    tracep->declBus(c+607,0,"q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 16,0);
    tracep->popPrefix();
    tracep->pushPrefix("u_sync", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBit(c+632,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+5,0,"rst",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+640,0,"start",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+608,0,"busy",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+286,0,"done",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+289,0,"r_raddr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+282,0,"r_rdata",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+288,0,"offset",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+287,0,"fail",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+609,0,"run",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+610,0,"noise",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+611,0,"d",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+612,0,"cnt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 9,0);
    tracep->declBit(c+613,0,"v1",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+614,0,"v2",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+615,0,"ii",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 30,0);
    tracep->declBus(c+616,0,"qq",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 30,0);
    tracep->declQuad(c+617,0,"acc",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 40,0);
    tracep->declQuad(c+619,0,"thr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 42,0);
    tracep->declBus(c+621,0,"i",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->declBus(c+622,0,"q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->declBus(c+623,0,"len",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 9,0);
    tracep->declBit(c+624,0,"issue",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+625,0,"summed",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+626,0,"hit",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("u_train", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBit(c+632,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+5,0,"rst",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+627,0,"start",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+628,0,"busy",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+351,0,"done",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+350,0,"m_valid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+662,0,"m_ready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+352,0,"m_data",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+629,0,"m_sof",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+630,0,"m_eof",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+631,0,"t",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->popPrefix();
    tracep->popPrefix();
    tracep->popPrefix();
}

VL_ATTR_COLD void Vtb_matrix___024root__trace_init_top(Vtb_matrix___024root* vlSelf, VerilatedFst* tracep) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root__trace_init_top\n"); );
    // Body
    Vtb_matrix___024root__trace_init_sub__TOP__0(vlSelf, tracep);
}

VL_ATTR_COLD void Vtb_matrix___024root__trace_const_0(void* voidSelf, VerilatedFst::Buffer* bufp);
VL_ATTR_COLD void Vtb_matrix___024root__trace_full_0(void* voidSelf, VerilatedFst::Buffer* bufp);
void Vtb_matrix___024root__trace_chg_0(void* voidSelf, VerilatedFst::Buffer* bufp);
void Vtb_matrix___024root__trace_cleanup(void* voidSelf, VerilatedFst* /*unused*/);

VL_ATTR_COLD void Vtb_matrix___024root__trace_register(Vtb_matrix___024root* vlSelf, VerilatedFst* tracep) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root__trace_register\n"); );
    // Body
    tracep->addConstCb(&Vtb_matrix___024root__trace_const_0, 0U, vlSelf);
    tracep->addFullCb(&Vtb_matrix___024root__trace_full_0, 0U, vlSelf);
    tracep->addChgCb(&Vtb_matrix___024root__trace_chg_0, 0U, vlSelf);
    tracep->addCleanupCb(&Vtb_matrix___024root__trace_cleanup, vlSelf);
}

VL_ATTR_COLD void Vtb_matrix___024root__trace_const_0_sub_0(Vtb_matrix___024root* vlSelf, VerilatedFst::Buffer* bufp);

VL_ATTR_COLD void Vtb_matrix___024root__trace_const_0(void* voidSelf, VerilatedFst::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root__trace_const_0\n"); );
    // Init
    Vtb_matrix___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_matrix___024root*>(voidSelf);
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    // Body
    Vtb_matrix___024root__trace_const_0_sub_0((&vlSymsp->TOP), bufp);
}

VL_ATTR_COLD void Vtb_matrix___024root__trace_const_0_sub_0(Vtb_matrix___024root* vlSelf, VerilatedFst::Buffer* bufp) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root__trace_const_0_sub_0\n"); );
    // Init
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode);
    // Body
    bufp->fullIData(oldp+641,(0x80U),32);
    bufp->fullIData(oldp+642,(0x20U),32);
    bufp->fullIData(oldp+643,(0x10U),32);
    bufp->fullIData(oldp+644,(0x1000U),32);
    bufp->fullIData(oldp+645,(0x2220U),32);
    bufp->fullIData(oldp+646,(0xeU),32);
    bufp->fullIData(oldp+647,(1U),32);
    bufp->fullBit(oldp+648,(0U));
    bufp->fullSData(oldp+649,(0U),14);
    bufp->fullIData(oldp+650,(1U),32);
    bufp->fullIData(oldp+651,(0x1200U),32);
    bufp->fullIData(oldp+652,(0x2200U),32);
    bufp->fullIData(oldp+653,(0xcU),32);
    bufp->fullCData(oldp+654,(0U),3);
    bufp->fullCData(oldp+655,(1U),3);
    bufp->fullCData(oldp+656,(2U),3);
    bufp->fullCData(oldp+657,(3U),3);
    bufp->fullCData(oldp+658,(4U),3);
    bufp->fullCData(oldp+659,(5U),3);
    bufp->fullCData(oldp+660,(6U),3);
    bufp->fullCData(oldp+661,(7U),3);
    bufp->fullBit(oldp+662,(1U));
    bufp->fullBit(oldp+663,(1U));
    bufp->fullBit(oldp+664,(0U));
    bufp->fullCData(oldp+665,(0U),4);
    bufp->fullCData(oldp+666,(1U),4);
    bufp->fullCData(oldp+667,(2U),4);
    bufp->fullCData(oldp+668,(3U),4);
    bufp->fullCData(oldp+669,(4U),4);
    bufp->fullCData(oldp+670,(5U),4);
    bufp->fullCData(oldp+671,(6U),4);
    bufp->fullCData(oldp+672,(7U),4);
    bufp->fullCData(oldp+673,(8U),4);
    bufp->fullCData(oldp+674,(9U),4);
    bufp->fullCData(oldp+675,(0xaU),4);
    bufp->fullCData(oldp+676,(0xbU),4);
    bufp->fullCData(oldp+677,(0xcU),4);
    bufp->fullCData(oldp+678,(0xdU),4);
    bufp->fullIData(oldp+679,(8U),32);
    bufp->fullCData(oldp+680,(0U),2);
    bufp->fullCData(oldp+681,(1U),2);
    bufp->fullCData(oldp+682,(2U),2);
    bufp->fullCData(oldp+683,(3U),2);
    bufp->fullIData(oldp+684,(5U),32);
}

VL_ATTR_COLD void Vtb_matrix___024root__trace_full_0_sub_0(Vtb_matrix___024root* vlSelf, VerilatedFst::Buffer* bufp);

VL_ATTR_COLD void Vtb_matrix___024root__trace_full_0(void* voidSelf, VerilatedFst::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root__trace_full_0\n"); );
    // Init
    Vtb_matrix___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_matrix___024root*>(voidSelf);
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    // Body
    Vtb_matrix___024root__trace_full_0_sub_0((&vlSymsp->TOP), bufp);
}

VL_ATTR_COLD void Vtb_matrix___024root__trace_full_0_sub_0(Vtb_matrix___024root* vlSelf, VerilatedFst::Buffer* bufp) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_matrix__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_matrix___024root__trace_full_0_sub_0\n"); );
    // Init
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode);
    VlWide<3>/*95:0*/ __Vtemp_1;
    // Body
    bufp->fullSData(oldp+1,(vlSelf->tb_matrix__DOT____Vcellinp__dut__rx_timing),16);
    bufp->fullCData(oldp+2,(vlSelf->tb_matrix__DOT____Vcellinp__dut__csi_count),3);
    bufp->fullBit(oldp+3,((0xffffU == (IData)(vlSelf->tb_matrix__DOT____Vcellinp__dut__rx_timing))));
    bufp->fullBit(oldp+4,(vlSelf->tb_matrix__DOT__dut__DOT__rx_sync_bad));
    bufp->fullBit(oldp+5,(vlSelf->tb_matrix__DOT__rst));
    bufp->fullBit(oldp+6,(vlSelf->tb_matrix__DOT__tx_start));
    bufp->fullBit(oldp+7,(vlSelf->tb_matrix__DOT__rx_start));
    bufp->fullBit(oldp+8,(vlSelf->tb_matrix__DOT__rx_we));
    bufp->fullBit(oldp+9,(vlSelf->tb_matrix__DOT__csi_we));
    bufp->fullSData(oldp+10,(vlSelf->tb_matrix__DOT__addr),14);
    bufp->fullCData(oldp+11,(vlSelf->tb_matrix__DOT__idx),2);
    bufp->fullCData(oldp+12,(vlSelf->tb_matrix__DOT__raddr),2);
    bufp->fullWData(oldp+13,(vlSelf->tb_matrix__DOT__taps[0]),80);
    bufp->fullWData(oldp+16,(vlSelf->tb_matrix__DOT__taps[1]),80);
    bufp->fullWData(oldp+19,(vlSelf->tb_matrix__DOT__taps[2]),80);
    bufp->fullWData(oldp+22,(vlSelf->tb_matrix__DOT__taps[3]),80);
    bufp->fullWData(oldp+25,(vlSelf->tb_matrix__DOT__rxfile),2048);
    bufp->fullWData(oldp+89,(vlSelf->tb_matrix__DOT__tapfile),2048);
    bufp->fullWData(oldp+153,(vlSelf->tb_matrix__DOT__vcdfile),2048);
    bufp->fullIData(oldp+217,(vlSelf->tb_matrix__DOT__mode),32);
    bufp->fullIData(oldp+218,(vlSelf->tb_matrix__DOT__train),32);
    bufp->fullIData(oldp+219,(vlSelf->tb_matrix__DOT__count),32);
    bufp->fullIData(oldp+220,(vlSelf->tb_matrix__DOT__offset),32);
    bufp->fullIData(oldp+221,(vlSelf->tb_matrix__DOT__max_iters),32);
    bufp->fullIData(oldp+222,(vlSelf->tb_matrix__DOT__i),32);
    bufp->fullIData(oldp+223,(vlSelf->tb_matrix__DOT__seed),32);
    bufp->fullBit(oldp+224,((1U & vlSelf->tb_matrix__DOT__train)));
    bufp->fullCData(oldp+225,((3U & vlSelf->tb_matrix__DOT__mode)),2);
    bufp->fullCData(oldp+226,((0xffU & vlSelf->tb_matrix__DOT__max_iters)),8);
    bufp->fullWData(oldp+227,(vlSelf->tb_matrix__DOT__taps
                              [vlSelf->tb_matrix__DOT__idx]),80);
    bufp->fullBit(oldp+230,(vlSelf->tb_matrix__DOT__dut__DOT__go_tx));
    bufp->fullBit(oldp+231,(vlSelf->tb_matrix__DOT__dut__DOT__go_rx));
    bufp->fullBit(oldp+232,(vlSelf->tb_matrix__DOT__dut__DOT__tap_we));
    bufp->fullCData(oldp+233,(vlSelf->tb_matrix__DOT__dut__DOT__tap_waddr),2);
    bufp->fullWData(oldp+234,(vlSelf->tb_matrix__DOT__dut__DOT__tap_wdata),80);
    bufp->fullBit(oldp+237,((4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tstate))));
    bufp->fullBit(oldp+238,((4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))));
    bufp->fullIData(oldp+239,(vlSelf->tb_matrix__DOT__flags),32);
    bufp->fullIData(oldp+240,(((0U == (7U & vlSelf->tb_matrix__DOT__flags))
                                ? vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__bits
                                : 0U)),32);
    bufp->fullIData(oldp+241,(((0U == (7U & vlSelf->tb_matrix__DOT__flags))
                                ? vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__errors
                                : 0U)),32);
    bufp->fullIData(oldp+242,(vlSelf->tb_matrix__DOT__tx_cyc),32);
    bufp->fullIData(oldp+243,(vlSelf->tb_matrix__DOT__rx_cyc),32);
    bufp->fullIData(oldp+244,(vlSelf->tb_matrix__DOT__clip_tx),32);
    bufp->fullIData(oldp+245,(vlSelf->tb_matrix__DOT__clip_rx),32);
    bufp->fullCData(oldp+246,(vlSelf->tb_matrix__DOT__iters),8);
    bufp->fullCData(oldp+247,(vlSelf->tb_matrix__DOT__tap_count),8);
    bufp->fullSData(oldp+248,(vlSelf->tb_matrix__DOT__sync_offset),16);
    bufp->fullWData(oldp+249,(vlSelf->tb_matrix__DOT__tap_rdata),80);
    bufp->fullBit(oldp+252,((0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tstate))));
    bufp->fullSData(oldp+253,(vlSelf->tb_matrix__DOT__dut__DOT__tx_len),16);
    bufp->fullIData(oldp+254,(vlSelf->tb_matrix__DOT__dut__DOT__txr_rdata),32);
    bufp->fullBit(oldp+255,((0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))));
    bufp->fullCData(oldp+256,(vlSelf->tb_matrix__DOT__dut__DOT__tstate),3);
    bufp->fullCData(oldp+257,(vlSelf->tb_matrix__DOT__dut__DOT__rstate),3);
    bufp->fullBit(oldp+258,(vlSelf->tb_matrix__DOT__dut__DOT__idle));
    bufp->fullBit(oldp+259,(vlSelf->tb_matrix__DOT__dut__DOT__tx_tr));
    bufp->fullBit(oldp+260,(vlSelf->tb_matrix__DOT__dut__DOT__rx_tr));
    bufp->fullCData(oldp+261,(vlSelf->tb_matrix__DOT__dut__DOT__tap_bad),4);
    bufp->fullBit(oldp+262,((5U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))));
    bufp->fullCData(oldp+263,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__p),2);
    bufp->fullCData(oldp+264,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__tap),2);
    bufp->fullBit(oldp+265,((6U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state))));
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
    bufp->fullWData(oldp+266,(__Vtemp_1),80);
    bufp->fullBit(oldp+269,(vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__ref_bit_ram__a_we));
    bufp->fullBit(oldp+270,(vlSelf->tb_matrix__DOT__dut__DOT__map_valid));
    bufp->fullCData(oldp+271,(vlSelf->tb_matrix__DOT__dut__DOT__prbs_data),2);
    bufp->fullCData(oldp+272,(vlSelf->tb_matrix__DOT__dut__DOT__ref_rdata),2);
    bufp->fullSData(oldp+273,(vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__idx),12);
    bufp->fullSData(oldp+274,(vlSelf->tb_matrix__DOT__dut__DOT__map_index),12);
    bufp->fullSData(oldp+275,(vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__idx),12);
    bufp->fullQData(oldp+276,(vlSelf->tb_matrix__DOT__dut__DOT__map_data),48);
    bufp->fullBit(oldp+278,(vlSelf->tb_matrix__DOT__dut__DOT__fill_done));
    bufp->fullBit(oldp+279,((3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__state))));
    bufp->fullBit(oldp+280,((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__state))));
    bufp->fullSData(oldp+281,(vlSelf->tb_matrix__DOT__dut__DOT__rx_raddr),14);
    bufp->fullIData(oldp+282,(vlSelf->tb_matrix__DOT__dut__DOT__rx_rdata),32);
    bufp->fullSData(oldp+283,((((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__m) 
                                << 5U) | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__n))),12);
    bufp->fullQData(oldp+284,((((QData)((IData)((0xfU 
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
    bufp->fullBit(oldp+286,(vlSelf->tb_matrix__DOT__dut__DOT__fs_done));
    bufp->fullBit(oldp+287,(vlSelf->tb_matrix__DOT__dut__DOT__fs_fail));
    bufp->fullCData(oldp+288,(vlSelf->tb_matrix__DOT__dut__DOT__fs_offset),5);
    bufp->fullSData(oldp+289,(((0xf00U & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__cnt) 
                                          << 8U)) | 
                               ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__noise)
                                 ? (0x40U | (0x1fU 
                                             & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__cnt) 
                                                >> 4U)))
                                 : (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__d)))),12);
    bufp->fullSData(oldp+290,((0x3fffU & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__ptr))),14);
    bufp->fullBit(oldp+291,(vlSelf->tb_matrix__DOT__dut__DOT__synced));
    bufp->fullBit(oldp+292,((7U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state))));
    bufp->fullBit(oldp+293,(vlSelf->tb_matrix__DOT__dut__DOT__est_fail));
    bufp->fullBit(oldp+294,(vlSelf->tb_matrix__DOT__dut__DOT__est_trunc));
    bufp->fullSData(oldp+295,(((0xf00U & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__cnt) 
                                          << 8U)) | 
                               (0xffU & ((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state))
                                          ? (0x40U 
                                             | (0x1fU 
                                                & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__cnt) 
                                                   >> 4U)))
                                          : ((0x1fU 
                                              & (IData)(vlSelf->tb_matrix__DOT__sync_offset)) 
                                             + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__d)))))),12);
    bufp->fullCData(oldp+296,(vlSelf->tb_matrix__DOT__dut__DOT__est_count),3);
    bufp->fullBit(oldp+297,(vlSelf->tb_matrix__DOT__dut__DOT__est_start));
    bufp->fullBit(oldp+298,(vlSelf->tb_matrix__DOT__dut__DOT__measured));
    bufp->fullSData(oldp+299,(((IData)(vlSelf->tb_matrix__DOT__dut__DOT__measured)
                                ? (IData)(vlSelf->tb_matrix__DOT__sync_offset)
                                : ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__synced)
                                    ? (IData)(vlSelf->tb_matrix__DOT__dut__DOT__fs_offset)
                                    : (IData)(vlSelf->tb_matrix__DOT____Vcellinp__dut__rx_timing)))),16);
    bufp->fullBit(oldp+300,((0xdU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))));
    bufp->fullBit(oldp+301,(vlSelf->tb_matrix__DOT__dut__DOT__cg_fail));
    bufp->fullBit(oldp+302,(((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z_we) 
                             & ((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state)) 
                                | (8U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))))));
    bufp->fullSData(oldp+303,(((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))
                                ? (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__xa7)
                                : (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__i))),12);
    bufp->fullSData(oldp+304,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__o),12);
    bufp->fullQData(oldp+305,(((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))
                                ? 0ULL : vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z)),48);
    bufp->fullQData(oldp+307,(vlSelf->tb_matrix__DOT__dut__DOT__grid_b),48);
    bufp->fullCData(oldp+309,(vlSelf->tb_matrix__DOT__dut__DOT__cg_rounds),8);
    bufp->fullBit(oldp+310,((4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state))));
    bufp->fullBit(oldp+311,(((3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state)) 
                             & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__t_sv))));
    bufp->fullBit(oldp+312,((4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state))));
    bufp->fullBit(oldp+313,(((3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state)) 
                             & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__r_sv))));
    bufp->fullSData(oldp+314,((((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__row) 
                                << 5U) | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__col))),12);
    bufp->fullSData(oldp+315,((((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__row) 
                                << 5U) | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__col))),12);
    bufp->fullQData(oldp+316,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem
                              [vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt]),48);
    bufp->fullQData(oldp+318,(vlSelf->tb_matrix__DOT__dut__DOT__grid_a),48);
    bufp->fullBit(oldp+320,((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state))));
    bufp->fullBit(oldp+321,(((0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate)) 
                             & (0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__state)))));
    bufp->fullBit(oldp+322,(((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state)) 
                             & (0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__col)))));
    bufp->fullBit(oldp+323,(((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state)) 
                             & (0x1fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__col)))));
    bufp->fullBit(oldp+324,(vlSelf->tb_matrix__DOT__dut__DOT__t_sv));
    bufp->fullBit(oldp+325,((3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state))));
    bufp->fullBit(oldp+326,((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state))));
    bufp->fullBit(oldp+327,(((0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__state)) 
                             & (0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate)))));
    bufp->fullBit(oldp+328,(((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state)) 
                             & (0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__col)))));
    bufp->fullBit(oldp+329,(((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state)) 
                             & (0x1fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__col)))));
    bufp->fullBit(oldp+330,(vlSelf->tb_matrix__DOT__dut__DOT__r_sv));
    bufp->fullBit(oldp+331,((3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state))));
    bufp->fullBit(oldp+332,((0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))));
    bufp->fullBit(oldp+333,(((0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))
                              ? (2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state))
                              : (2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state)))));
    bufp->fullBit(oldp+334,((0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__state))));
    bufp->fullBit(oldp+335,(vlSelf->tb_matrix__DOT__dut__DOT__f_ssof));
    bufp->fullBit(oldp+336,(((0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))
                              ? ((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state)) 
                                 & (0x1fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__col)))
                              : ((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state)) 
                                 & (0x1fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__col))))));
    bufp->fullBit(oldp+337,((4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__state))));
    bufp->fullBit(oldp+338,(((0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))
                              ? (3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state))
                              : (3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_tx__DOT__state)))));
    bufp->fullBit(oldp+339,(vlSelf->tb_matrix__DOT__dut__DOT__fft_sat));
    bufp->fullSData(oldp+340,(((0xfe0U & (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__j) 
                                           - (IData)(0x10U)) 
                                          << 5U)) | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__n))),12);
    bufp->fullBit(oldp+341,((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tstate))));
    bufp->fullBit(oldp+342,((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate))));
    bufp->fullBit(oldp+343,((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__state))));
    bufp->fullBit(oldp+344,(((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__state)) 
                             & ((0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__n)) 
                                & (0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__j))))));
    bufp->fullBit(oldp+345,(((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__state)) 
                             & ((0x1fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__n)) 
                                & (0x8fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__j))))));
    bufp->fullBit(oldp+346,(vlSelf->tb_matrix__DOT__dut__DOT__q_valid));
    bufp->fullBit(oldp+347,(vlSelf->tb_matrix__DOT__dut__DOT__q_eof));
    bufp->fullBit(oldp+348,(vlSelf->tb_matrix__DOT__dut__DOT__q_clip));
    bufp->fullIData(oldp+349,(vlSelf->tb_matrix__DOT__dut__DOT__q_data),32);
    bufp->fullBit(oldp+350,(vlSelf->tb_matrix__DOT__dut__DOT__tr_valid));
    bufp->fullBit(oldp+351,(vlSelf->tb_matrix__DOT__dut__DOT__tr_done));
    bufp->fullIData(oldp+352,((((IData)(vlSelf->tb_matrix__DOT__dut__DOT__tr_valid) 
                                & (0U == (0xffU & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_train__DOT__t))))
                                ? 0x2000U : 0U)),32);
    bufp->fullBit(oldp+353,((3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__state))));
    bufp->fullBit(oldp+354,((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__state))));
    bufp->fullCData(oldp+355,(((2U & ((IData)((vlSelf->tb_matrix__DOT__dut__DOT__grid_b 
                                               >> 0x2fU)) 
                                      << 1U)) | (1U 
                                                 & (IData)(
                                                           (vlSelf->tb_matrix__DOT__dut__DOT__grid_b 
                                                            >> 0x17U))))),2);
    bufp->fullBit(oldp+356,((0U == (7U & vlSelf->tb_matrix__DOT__flags))));
    bufp->fullBit(oldp+357,(vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__pending));
    bufp->fullCData(oldp+358,(vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__got),2);
    bufp->fullIData(oldp+359,(vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__bits),32);
    bufp->fullIData(oldp+360,(vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__errors),32);
    bufp->fullCData(oldp+361,(vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__diff),2);
    bufp->fullCData(oldp+362,(vlSelf->tb_matrix__DOT__dut__DOT__u_ber__DOT__wrong),2);
    bufp->fullBit(oldp+363,((0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))));
    bufp->fullSData(oldp+364,(((IData)(vlSelf->tb_matrix__DOT__dut__DOT__rx_tr)
                                ? 0x1000U : 0U)),16);
    bufp->fullCData(oldp+365,((7U & (IData)(vlSelf->tb_matrix__DOT__tap_count))),3);
    bufp->fullCData(oldp+366,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state),4);
    bufp->fullBit(oldp+367,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__go));
    bufp->fullQData(oldp+368,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__rho),64);
    bufp->fullQData(oldp+370,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__rho0),64);
    bufp->fullQData(oldp+372,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__acc),64);
    bufp->fullBit(oldp+374,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__is_chan));
    bufp->fullBit(oldp+375,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__is_div));
    bufp->fullBit(oldp+376,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__is_pass));
    bufp->fullSData(oldp+377,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__xa7),12);
    bufp->fullSData(oldp+378,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_waddr),12);
    bufp->fullQData(oldp+379,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_wdata),48);
    bufp->fullQData(oldp+381,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__r_q),48);
    bufp->fullQData(oldp+383,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__p_q),48);
    bufp->fullQData(oldp+385,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__q_q),48);
    bufp->fullQData(oldp+387,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__t_q),48);
    bufp->fullQData(oldp+389,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z),48);
    bufp->fullBit(oldp+391,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_we));
    bufp->fullBit(oldp+392,((3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__state))));
    bufp->fullBit(oldp+393,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__ch_sat));
    bufp->fullBit(oldp+394,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z_we));
    bufp->fullBit(oldp+395,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__z_sat));
    bufp->fullSData(oldp+396,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__i),12);
    bufp->fullSData(oldp+397,(((4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state))
                                ? (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__xa7)
                                : (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__i))),12);
    bufp->fullBit(oldp+398,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__run));
    bufp->fullBit(oldp+399,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__v1));
    bufp->fullQData(oldp+400,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__p2),48);
    bufp->fullQData(oldp+402,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__p3),48);
    bufp->fullBit(oldp+404,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__pass_done));
    bufp->fullBit(oldp+405,((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__state))));
    bufp->fullBit(oldp+406,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__div_err));
    bufp->fullIData(oldp+407,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__quot),32);
    bufp->fullQData(oldp+408,(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__dot),64);
    bufp->fullBit(oldp+410,((1U & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__is_chan)
                                    ? (3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_chan__DOT__state))
                                    : ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__is_pass)
                                        ? (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__pass_done)
                                        : ((~ (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__is_div)) 
                                           | (2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__u_div__DOT__state))))))));
    bufp->fullBit(oldp+411,((((~ (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tx_tr)) 
                              & (IData)(vlSelf->tb_matrix__DOT__dut__DOT____VdfgTmp_h3de7db6f__0)) 
                             | ((5U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tstate)) 
                                & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tr_done)))));
    bufp->fullBit(oldp+412,((0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__state))));
    bufp->fullBit(oldp+413,((3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__state))));
    bufp->fullCData(oldp+414,(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__state),2);
    bufp->fullCData(oldp+415,(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__n),5);
    bufp->fullCData(oldp+416,(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__j),8);
    bufp->fullCData(oldp+417,((0xffU & ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__j) 
                                        - (IData)(0x10U)))),8);
    bufp->fullBit(oldp+418,((0x8fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cp__DOT__j))));
    bufp->fullBit(oldp+419,((0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__state))));
    bufp->fullCData(oldp+420,(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__state),2);
    bufp->fullCData(oldp+421,(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__m),7);
    bufp->fullCData(oldp+422,(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__n),5);
    bufp->fullSData(oldp+423,(vlSelf->tb_matrix__DOT__dut__DOT__u_cpr__DOT__ptr),16);
    bufp->fullBit(oldp+424,(((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate)) 
                             & (4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state)))));
    bufp->fullBit(oldp+425,((0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__state))));
    bufp->fullBit(oldp+426,(((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__state)) 
                             & (0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__idx)))));
    bufp->fullBit(oldp+427,(((2U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__state)) 
                             & (0xfffU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__idx)))));
    bufp->fullCData(oldp+428,(vlSelf->tb_matrix__DOT__dut__DOT__u_demap__DOT__state),2);
    bufp->fullBit(oldp+429,((0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state))));
    bufp->fullCData(oldp+430,((0x1fU & (IData)(vlSelf->tb_matrix__DOT__sync_offset))),5);
    bufp->fullCData(oldp+431,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state),3);
    bufp->fullSData(oldp+432,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__cnt),10);
    bufp->fullCData(oldp+433,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__scan),5);
    bufp->fullQData(oldp+434,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__thr),43);
    bufp->fullCData(oldp+436,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_d[0]),5);
    bufp->fullCData(oldp+437,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_d[1]),5);
    bufp->fullCData(oldp+438,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_d[2]),5);
    bufp->fullCData(oldp+439,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_d[3]),5);
    bufp->fullQData(oldp+440,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_e[0]),36);
    bufp->fullQData(oldp+442,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_e[1]),36);
    bufp->fullQData(oldp+444,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_e[2]),36);
    bufp->fullQData(oldp+446,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__path_e[3]),36);
    bufp->fullIData(oldp+448,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__inc),32);
    bufp->fullBit(oldp+449,(((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT____VdfgTmp_h354d62a4__0) 
                             | ((3U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state)) 
                                | (5U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state))))));
    bufp->fullSData(oldp+450,(((1U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__state))
                                ? 0x200U : 0x10U)),10);
    bufp->fullBit(oldp+451,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__issue));
    bufp->fullCData(oldp+452,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__d),5);
    bufp->fullCData(oldp+453,((0xffU & ((0x1fU & (IData)(vlSelf->tb_matrix__DOT__sync_offset)) 
                                        + (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__d)))),8);
    bufp->fullCData(oldp+454,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__v),4);
    bufp->fullCData(oldp+455,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__first),4);
    bufp->fullCData(oldp+456,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__last),4);
    bufp->fullIData(oldp+457,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__z2),32);
    bufp->fullIData(oldp+458,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__z3),32);
    bufp->fullIData(oldp+459,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__z4),32);
    bufp->fullIData(oldp+460,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__z5),32);
    bufp->fullIData(oldp+461,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__c),18);
    bufp->fullIData(oldp+462,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__s),18);
    bufp->fullBit(oldp+463,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_valid));
    bufp->fullQData(oldp+464,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_re),64);
    bufp->fullQData(oldp+466,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_im),64);
    bufp->fullQData(oldp+468,((0x7ffffffffffULL & (3ULL 
                                                   * 
                                                   (0x1ffffffffffULL 
                                                    & vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__m_re)))),43);
    bufp->fullBit(oldp+470,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__hit));
    bufp->fullCData(oldp+471,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__lo_a),2);
    bufp->fullCData(oldp+472,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__lo_b),2);
    bufp->fullCData(oldp+473,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__weak),2);
    bufp->fullBit(oldp+474,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__ang_done));
    bufp->fullIData(oldp+475,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__angle),32);
    bufp->fullQData(oldp+476,((0x7fffffffffULL & (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__u 
                                                  >> 0x14U))),39);
    bufp->fullBit(oldp+478,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__back));
    bufp->fullBit(oldp+479,(((0x1fffffffffc0000ULL 
                              & (vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__u_ang__DOT__u 
                                 >> 2U)) < (0x1ffffffffffffffULL 
                                            & (0x62ceULL 
                                               * vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__thr)))));
    bufp->fullIData(oldp+480,(((IData)(0x80U) + vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__angle)),32);
    bufp->fullQData(oldp+481,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gi),45);
    bufp->fullQData(oldp+483,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gq),45);
    bufp->fullBit(oldp+485,(((vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gi 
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
    bufp->fullIData(oldp+486,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__gain),32);
    bufp->fullIData(oldp+487,(vlSelf->tb_matrix__DOT__dut__DOT__u_est__DOT__n),32);
    bufp->fullBit(oldp+488,(((4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__state)) 
                             & (0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt)))));
    bufp->fullBit(oldp+489,(((4U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__state)) 
                             & (0x1fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt)))));
    bufp->fullCData(oldp+490,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__state),3);
    bufp->fullCData(oldp+491,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt),5);
    bufp->fullCData(oldp+492,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__stage),3);
    bufp->fullBit(oldp+493,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__scaling));
    bufp->fullBit(oldp+494,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__inv));
    bufp->fullQData(oldp+495,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[0]),48);
    bufp->fullQData(oldp+497,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[1]),48);
    bufp->fullQData(oldp+499,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[2]),48);
    bufp->fullQData(oldp+501,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[3]),48);
    bufp->fullQData(oldp+503,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[4]),48);
    bufp->fullQData(oldp+505,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[5]),48);
    bufp->fullQData(oldp+507,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[6]),48);
    bufp->fullQData(oldp+509,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[7]),48);
    bufp->fullQData(oldp+511,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[8]),48);
    bufp->fullQData(oldp+513,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[9]),48);
    bufp->fullQData(oldp+515,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[10]),48);
    bufp->fullQData(oldp+517,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[11]),48);
    bufp->fullQData(oldp+519,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[12]),48);
    bufp->fullQData(oldp+521,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[13]),48);
    bufp->fullQData(oldp+523,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[14]),48);
    bufp->fullQData(oldp+525,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[15]),48);
    bufp->fullQData(oldp+527,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[16]),48);
    bufp->fullQData(oldp+529,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[17]),48);
    bufp->fullQData(oldp+531,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[18]),48);
    bufp->fullQData(oldp+533,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[19]),48);
    bufp->fullQData(oldp+535,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[20]),48);
    bufp->fullQData(oldp+537,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[21]),48);
    bufp->fullQData(oldp+539,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[22]),48);
    bufp->fullQData(oldp+541,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[23]),48);
    bufp->fullQData(oldp+543,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[24]),48);
    bufp->fullQData(oldp+545,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[25]),48);
    bufp->fullQData(oldp+547,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[26]),48);
    bufp->fullQData(oldp+549,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[27]),48);
    bufp->fullQData(oldp+551,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[28]),48);
    bufp->fullQData(oldp+553,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[29]),48);
    bufp->fullQData(oldp+555,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[30]),48);
    bufp->fullQData(oldp+557,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__mem[31]),48);
    bufp->fullIData(oldp+559,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__bitrev__Vstatic__i),32);
    bufp->fullQData(oldp+560,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q),48);
    bufp->fullBit(oldp+562,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__half));
    bufp->fullBit(oldp+563,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__rest));
    bufp->fullCData(oldp+564,((0x1fU & ((IData)(1U) 
                                        << (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__stage)))),5);
    bufp->fullCData(oldp+565,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__pos),5);
    bufp->fullCData(oldp+566,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ia),5);
    bufp->fullCData(oldp+567,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ib),5);
    bufp->fullCData(oldp+568,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__k),4);
    bufp->fullIData(oldp+569,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cos_k),18);
    bufp->fullIData(oldp+570,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__sin_k),18);
    bufp->fullIData(oldp+571,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ar),24);
    bufp->fullIData(oldp+572,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ai),24);
    bufp->fullIData(oldp+573,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__br),24);
    bufp->fullIData(oldp+574,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__bi),24);
    bufp->fullIData(oldp+575,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__wr),18);
    bufp->fullIData(oldp+576,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__wi),18);
    bufp->fullQData(oldp+577,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__p_rr),42);
    bufp->fullQData(oldp+579,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__p_ii),42);
    bufp->fullQData(oldp+581,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__p_ri),42);
    bufp->fullQData(oldp+583,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__p_ir),42);
    bufp->fullIData(oldp+585,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__tr),25);
    bufp->fullIData(oldp+586,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ti),25);
    bufp->fullIData(oldp+587,((0xffffffU & vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__tr)),24);
    bufp->fullIData(oldp+588,((0xffffffU & vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__ti)),24);
    bufp->fullBit(oldp+589,((2U > (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__stage))));
    bufp->fullIData(oldp+590,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__xr),25);
    bufp->fullIData(oldp+591,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__xi),25);
    bufp->fullIData(oldp+592,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__yr),25);
    bufp->fullIData(oldp+593,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__yi),25);
    bufp->fullBit(oldp+594,((0x1fU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt))));
    bufp->fullBit(oldp+595,((0xfU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__cnt))));
    bufp->fullCData(oldp+596,(vlSelf->tb_matrix__DOT__dut__DOT__u_fft__DOT__widx),5);
    bufp->fullBit(oldp+597,((0U != (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_otfs_rx__DOT__u_rows__DOT__state))));
    bufp->fullBit(oldp+598,(vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__busy));
    bufp->fullBit(oldp+599,(vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__done));
    bufp->fullBit(oldp+600,(((IData)(vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__ref_bit_ram__a_we) 
                             & (0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__idx)))));
    bufp->fullBit(oldp+601,(((IData)(vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__ref_bit_ram__a_we) 
                             & (0xfffU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__idx)))));
    bufp->fullIData(oldp+602,(vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__s),32);
    bufp->fullIData(oldp+603,(vlSelf->tb_matrix__DOT__dut__DOT__u_prbs__DOT__s1),32);
    bufp->fullBit(oldp+604,(vlSelf->tb_matrix__DOT__dut__DOT__u_quant__DOT__m_sof));
    bufp->fullIData(oldp+605,(vlSelf->tb_matrix__DOT__dut__DOT__u_quant__DOT__q16__Vstatic__r),21);
    bufp->fullIData(oldp+606,(vlSelf->tb_matrix__DOT__dut__DOT__u_quant__DOT__i),17);
    bufp->fullIData(oldp+607,(vlSelf->tb_matrix__DOT__dut__DOT__u_quant__DOT__q),17);
    bufp->fullBit(oldp+608,(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__busy));
    bufp->fullBit(oldp+609,(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__run));
    bufp->fullBit(oldp+610,(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__noise));
    bufp->fullCData(oldp+611,(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__d),5);
    bufp->fullSData(oldp+612,(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__cnt),10);
    bufp->fullBit(oldp+613,(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__v1));
    bufp->fullBit(oldp+614,(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__v2));
    bufp->fullIData(oldp+615,(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__ii),31);
    bufp->fullIData(oldp+616,(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__qq),31);
    bufp->fullQData(oldp+617,(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__acc),41);
    bufp->fullQData(oldp+619,(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__thr),43);
    bufp->fullSData(oldp+621,((0xffffU & vlSelf->tb_matrix__DOT__dut__DOT__rx_rdata)),16);
    bufp->fullSData(oldp+622,((vlSelf->tb_matrix__DOT__dut__DOT__rx_rdata 
                               >> 0x10U)),16);
    bufp->fullSData(oldp+623,(((IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__noise)
                                ? 0x200U : 0x10U)),10);
    bufp->fullBit(oldp+624,(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__issue));
    bufp->fullBit(oldp+625,(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__summed));
    bufp->fullBit(oldp+626,(vlSelf->tb_matrix__DOT__dut__DOT__u_sync__DOT__hit));
    bufp->fullBit(oldp+627,(((IData)(vlSelf->tb_matrix__DOT__dut__DOT____VdfgTmp_h3de7db6f__0) 
                             & (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tx_tr))));
    bufp->fullBit(oldp+628,(((IData)(vlSelf->tb_matrix__DOT__dut__DOT__tr_done) 
                             | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__tr_valid))));
    bufp->fullBit(oldp+629,(((IData)(vlSelf->tb_matrix__DOT__dut__DOT__tr_valid) 
                             & (0U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_train__DOT__t)))));
    bufp->fullBit(oldp+630,(((IData)(vlSelf->tb_matrix__DOT__dut__DOT__tr_valid) 
                             & (0xfffU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_train__DOT__t)))));
    bufp->fullSData(oldp+631,(vlSelf->tb_matrix__DOT__dut__DOT__u_train__DOT__t),12);
    bufp->fullBit(oldp+632,(vlSelf->tb_matrix__DOT__clk));
    bufp->fullIData(oldp+633,(vlSelf->tb_matrix__DOT____Vcellinp__dut__rxw_wdata),32);
    bufp->fullBit(oldp+634,(vlSelf->tb_matrix__DOT__dut__DOT__rx_csi_bad));
    bufp->fullBit(oldp+635,(vlSelf->tb_matrix__DOT__dut__DOT__rx_bad));
    bufp->fullBit(oldp+636,((((IData)(vlSelf->tb_matrix__DOT__dut__DOT____VdfgTmp_h4ccaf9d3__0) 
                              & ((0xffffU != (IData)(vlSelf->tb_matrix__DOT____Vcellinp__dut__rx_timing)) 
                                 & (2U != (3U & vlSelf->tb_matrix__DOT__mode)))) 
                             | (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__synced) 
                                 & (2U != (3U & vlSelf->tb_matrix__DOT__mode))) 
                                | (IData)(vlSelf->tb_matrix__DOT__dut__DOT__measured)))));
    bufp->fullBit(oldp+637,((((IData)(vlSelf->tb_matrix__DOT__dut__DOT____VdfgTmp_h1b1d9674__0) 
                              & (0U == (3U & vlSelf->tb_matrix__DOT__mode))) 
                             | ((5U == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__rstate)) 
                                & ((~ (IData)(vlSelf->tb_matrix__DOT__dut__DOT__cg_fail)) 
                                   & (0xdU == (IData)(vlSelf->tb_matrix__DOT__dut__DOT__u_cg__DOT__state)))))));
    bufp->fullBit(oldp+638,(((IData)(vlSelf->tb_matrix__DOT__dut__DOT____VdfgTmp_h1b1d9674__0) 
                             & (0U != (3U & vlSelf->tb_matrix__DOT__mode)))));
    bufp->fullSData(oldp+639,((0xffffU & (((IData)(vlSelf->tb_matrix__DOT__dut__DOT__measured)
                                            ? (IData)(vlSelf->tb_matrix__DOT__sync_offset)
                                            : ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__synced)
                                                ? (IData)(vlSelf->tb_matrix__DOT__dut__DOT__fs_offset)
                                                : (IData)(vlSelf->tb_matrix__DOT____Vcellinp__dut__rx_timing))) 
                                          + ((1U & 
                                              ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__measured) 
                                               | ((IData)(vlSelf->tb_matrix__DOT__dut__DOT__synced) 
                                                  | vlSelf->tb_matrix__DOT__train)))
                                              ? 0x1000U
                                              : 0U)))),16);
    bufp->fullBit(oldp+640,(vlSelf->tb_matrix__DOT__dut__DOT____Vcellinp__u_sync__start));
}
