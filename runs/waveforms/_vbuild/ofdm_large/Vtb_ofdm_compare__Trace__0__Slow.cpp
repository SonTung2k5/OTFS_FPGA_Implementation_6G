// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals
#include "verilated_fst_c.h"
#include "Vtb_ofdm_compare__Syms.h"


VL_ATTR_COLD void Vtb_ofdm_compare___024root__trace_init_sub__TOP__0(Vtb_ofdm_compare___024root* vlSelf, VerilatedFst* tracep) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root__trace_init_sub__TOP__0\n"); );
    // Init
    const int c = vlSymsp->__Vm_baseCode;
    // Body
    tracep->pushPrefix("tb_ofdm_compare", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+383,0,"M",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+384,0,"N",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+385,0,"CP",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+386,0,"LDATA",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+387,0,"LRX",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+388,0,"AW_TX",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+388,0,"AW_RX",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+375,0,"clk",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+1,0,"rst",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+2,0,"tx_start",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+3,0,"rx_start",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+4,0,"rx_we",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+5,0,"csi_we",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+6,0,"tx_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 12,0);
    tracep->declBus(c+7,0,"rx_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 12,0);
    tracep->declBus(c+8,0,"idx",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->pushPrefix("taps", VerilatedTracePrefixType::ARRAY_UNPACKED);
    for (int i = 0; i < 4; ++i) {
        tracep->declArray(c+9+i*3,0,"",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, true,(i+0), 79,0);
    }
    tracep->popPrefix();
    tracep->declArray(c+21,0,"txout_file",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2047,0);
    tracep->declArray(c+85,0,"rxfile",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2047,0);
    tracep->declArray(c+149,0,"tapfile",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2047,0);
    tracep->declArray(c+213,0,"vcdfile",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2047,0);
    tracep->declBus(c+277,0,"mode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INTEGER, false,-1, 31,0);
    tracep->declBus(c+278,0,"count",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INTEGER, false,-1, 31,0);
    tracep->declBus(c+279,0,"offset",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INTEGER, false,-1, 31,0);
    tracep->declBus(c+280,0,"i",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INTEGER, false,-1, 31,0);
    tracep->declBus(c+281,0,"seed",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INTEGER, false,-1, 31,0);
    tracep->declBus(c+282,0,"fd",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INTEGER, false,-1, 31,0);
    tracep->declBus(c+283,0,"phase",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INTEGER, false,-1, 31,0);
    tracep->declBit(c+287,0,"tx_done",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+288,0,"rx_done",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+289,0,"tx_len",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->declBus(c+290,0,"txr_rdata",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+291,0,"checked",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+292,0,"bit_errors",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+293,0,"tx_cyc",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+294,0,"rx_cyc",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+295,0,"clip_tx",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+296,0,"clip_rx",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->pushPrefix("dut", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+383,0,"M",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+384,0,"N",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+385,0,"LCP",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+375,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+1,0,"rst",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+2,0,"tx_start",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+281,0,"tx_seed",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+297,0,"tx_busy",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+287,0,"tx_done",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+289,0,"tx_len",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->declBus(c+6,0,"txr_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 12,0);
    tracep->declBus(c+290,0,"txr_rdata",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+4,0,"rxw_we",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+7,0,"rxw_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 12,0);
    tracep->declBus(c+376,0,"rxw_wdata",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+3,0,"rx_start",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+284,0,"rx_mode",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+285,0,"rx_timing",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->declBit(c+298,0,"rx_busy",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+288,0,"rx_done",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+5,0,"csi_we",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+8,0,"csi_idx",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declArray(c+377,0,"csi_wdata",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 79,0);
    tracep->declBus(c+286,0,"csi_count",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+291,0,"bits_checked",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+292,0,"bit_errors",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+293,0,"tx_cycles",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+294,0,"rx_cycles",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+295,0,"clip_tx",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+296,0,"clip_rx",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+389,0,"MN",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+386,0,"LDATA",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+387,0,"LRX",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+390,0,"GW",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+391,0,"T_IDLE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+392,0,"T_FILL",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+393,0,"T_XFORM",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+394,0,"T_SEND",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+395,0,"T_DONE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+391,0,"R_IDLE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+392,0,"R_CP",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+393,0,"R_XFORM",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+394,0,"R_EQ",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+395,0,"R_DECIDE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+396,0,"R_DONE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+299,0,"tstate",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+300,0,"rstate",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+301,0,"idle",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+380,0,"go_tx",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+381,0,"go_rx",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+302,0,"eq_tap",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declArray(c+303,0,"tap_rdata",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 79,0);
    tracep->declBit(c+306,0,"prbs_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+397,0,"prbs_ready",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+307,0,"map_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+308,0,"prbs_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+309,0,"ref_rdata",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+310,0,"prbs_index",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+311,0,"map_index",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+312,0,"ref_raddr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+313,0,"map_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+315,0,"fill_done",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+316,0,"cpr_done",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+317,0,"cpr_we",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+318,0,"cpr_raddr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 12,0);
    tracep->declBus(c+319,0,"rx_rdata",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+320,0,"cpr_waddr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+321,0,"cpr_wdata",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+323,0,"t_done",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+324,0,"t_we",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+325,0,"r_done",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+326,0,"r_we",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+327,0,"t_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+328,0,"r_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+329,0,"t_wdata",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declQuad(c+329,0,"r_wdata",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declQuad(c+331,0,"grid_a",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declQuad(c+333,0,"grid_b",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+398,0,"t_inv",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+335,0,"t_mv",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+336,0,"t_mr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+337,0,"t_msof",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+338,0,"t_meof",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+339,0,"t_sv",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+340,0,"t_sr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+399,0,"r_inv",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+341,0,"r_mv",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+342,0,"r_mr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+343,0,"r_msof",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+344,0,"r_meof",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+345,0,"r_sv",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+346,0,"r_sr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+331,0,"t_md",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declQuad(c+329,0,"t_sd",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declQuad(c+331,0,"r_md",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declQuad(c+329,0,"r_sd",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+347,0,"f_inv",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+348,0,"f_sv",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+349,0,"f_sr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+350,0,"f_ssof",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+351,0,"f_seof",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+352,0,"f_mv",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+353,0,"f_mr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+354,0,"fft_sat",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+331,0,"f_sd",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declQuad(c+329,0,"f_md",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+355,0,"eq_done",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+356,0,"eq_we",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+357,0,"eq_raddr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+358,0,"eq_waddr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+359,0,"eq_wdata",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+361,0,"equalizing",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+362,0,"cp_raddr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+312,0,"dm_raddr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBit(c+363,0,"filling",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+364,0,"removing",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+365,0,"cp_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+397,0,"cp_ready",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+366,0,"cp_sof",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+367,0,"cp_eof",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+368,0,"q_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+369,0,"q_eof",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+370,0,"q_clip",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+333,0,"cp_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBus(c+371,0,"q_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+372,0,"dm_done",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+373,0,"dm_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+397,0,"dm_ready",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+374,0,"dm_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+312,0,"dm_index",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBit(c+382,0,"dm_start",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->popPrefix();
}

VL_ATTR_COLD void Vtb_ofdm_compare___024root__trace_init_top(Vtb_ofdm_compare___024root* vlSelf, VerilatedFst* tracep) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root__trace_init_top\n"); );
    // Body
    Vtb_ofdm_compare___024root__trace_init_sub__TOP__0(vlSelf, tracep);
}

VL_ATTR_COLD void Vtb_ofdm_compare___024root__trace_const_0(void* voidSelf, VerilatedFst::Buffer* bufp);
VL_ATTR_COLD void Vtb_ofdm_compare___024root__trace_full_0(void* voidSelf, VerilatedFst::Buffer* bufp);
void Vtb_ofdm_compare___024root__trace_chg_0(void* voidSelf, VerilatedFst::Buffer* bufp);
void Vtb_ofdm_compare___024root__trace_cleanup(void* voidSelf, VerilatedFst* /*unused*/);

VL_ATTR_COLD void Vtb_ofdm_compare___024root__trace_register(Vtb_ofdm_compare___024root* vlSelf, VerilatedFst* tracep) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root__trace_register\n"); );
    // Body
    tracep->addConstCb(&Vtb_ofdm_compare___024root__trace_const_0, 0U, vlSelf);
    tracep->addFullCb(&Vtb_ofdm_compare___024root__trace_full_0, 0U, vlSelf);
    tracep->addChgCb(&Vtb_ofdm_compare___024root__trace_chg_0, 0U, vlSelf);
    tracep->addCleanupCb(&Vtb_ofdm_compare___024root__trace_cleanup, vlSelf);
}

VL_ATTR_COLD void Vtb_ofdm_compare___024root__trace_const_0_sub_0(Vtb_ofdm_compare___024root* vlSelf, VerilatedFst::Buffer* bufp);

VL_ATTR_COLD void Vtb_ofdm_compare___024root__trace_const_0(void* voidSelf, VerilatedFst::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root__trace_const_0\n"); );
    // Init
    Vtb_ofdm_compare___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_ofdm_compare___024root*>(voidSelf);
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    // Body
    Vtb_ofdm_compare___024root__trace_const_0_sub_0((&vlSymsp->TOP), bufp);
}

VL_ATTR_COLD void Vtb_ofdm_compare___024root__trace_const_0_sub_0(Vtb_ofdm_compare___024root* vlSelf, VerilatedFst::Buffer* bufp) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root__trace_const_0_sub_0\n"); );
    // Init
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode);
    // Body
    bufp->fullIData(oldp+383,(0x80U),32);
    bufp->fullIData(oldp+384,(0x20U),32);
    bufp->fullIData(oldp+385,(0x10U),32);
    bufp->fullIData(oldp+386,(0x1200U),32);
    bufp->fullIData(oldp+387,(0x1220U),32);
    bufp->fullIData(oldp+388,(0xdU),32);
    bufp->fullIData(oldp+389,(0x1000U),32);
    bufp->fullIData(oldp+390,(0xcU),32);
    bufp->fullCData(oldp+391,(0U),3);
    bufp->fullCData(oldp+392,(1U),3);
    bufp->fullCData(oldp+393,(2U),3);
    bufp->fullCData(oldp+394,(3U),3);
    bufp->fullCData(oldp+395,(4U),3);
    bufp->fullCData(oldp+396,(5U),3);
    bufp->fullBit(oldp+397,(1U));
    bufp->fullBit(oldp+398,(1U));
    bufp->fullBit(oldp+399,(0U));
}

VL_ATTR_COLD void Vtb_ofdm_compare___024root__trace_full_0_sub_0(Vtb_ofdm_compare___024root* vlSelf, VerilatedFst::Buffer* bufp);

VL_ATTR_COLD void Vtb_ofdm_compare___024root__trace_full_0(void* voidSelf, VerilatedFst::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root__trace_full_0\n"); );
    // Init
    Vtb_ofdm_compare___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_ofdm_compare___024root*>(voidSelf);
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    // Body
    Vtb_ofdm_compare___024root__trace_full_0_sub_0((&vlSymsp->TOP), bufp);
}

VL_ATTR_COLD void Vtb_ofdm_compare___024root__trace_full_0_sub_0(Vtb_ofdm_compare___024root* vlSelf, VerilatedFst::Buffer* bufp) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_ofdm_compare___024root__trace_full_0_sub_0\n"); );
    // Init
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode);
    // Body
    bufp->fullBit(oldp+1,(vlSelf->tb_ofdm_compare__DOT__rst));
    bufp->fullBit(oldp+2,(vlSelf->tb_ofdm_compare__DOT__tx_start));
    bufp->fullBit(oldp+3,(vlSelf->tb_ofdm_compare__DOT__rx_start));
    bufp->fullBit(oldp+4,(vlSelf->tb_ofdm_compare__DOT__rx_we));
    bufp->fullBit(oldp+5,(vlSelf->tb_ofdm_compare__DOT__csi_we));
    bufp->fullSData(oldp+6,(vlSelf->tb_ofdm_compare__DOT__tx_addr),13);
    bufp->fullSData(oldp+7,(vlSelf->tb_ofdm_compare__DOT__rx_addr),13);
    bufp->fullCData(oldp+8,(vlSelf->tb_ofdm_compare__DOT__idx),2);
    bufp->fullWData(oldp+9,(vlSelf->tb_ofdm_compare__DOT__taps[0]),80);
    bufp->fullWData(oldp+12,(vlSelf->tb_ofdm_compare__DOT__taps[1]),80);
    bufp->fullWData(oldp+15,(vlSelf->tb_ofdm_compare__DOT__taps[2]),80);
    bufp->fullWData(oldp+18,(vlSelf->tb_ofdm_compare__DOT__taps[3]),80);
    bufp->fullWData(oldp+21,(vlSelf->tb_ofdm_compare__DOT__txout_file),2048);
    bufp->fullWData(oldp+85,(vlSelf->tb_ofdm_compare__DOT__rxfile),2048);
    bufp->fullWData(oldp+149,(vlSelf->tb_ofdm_compare__DOT__tapfile),2048);
    bufp->fullWData(oldp+213,(vlSelf->tb_ofdm_compare__DOT__vcdfile),2048);
    bufp->fullIData(oldp+277,(vlSelf->tb_ofdm_compare__DOT__mode),32);
    bufp->fullIData(oldp+278,(vlSelf->tb_ofdm_compare__DOT__count),32);
    bufp->fullIData(oldp+279,(vlSelf->tb_ofdm_compare__DOT__offset),32);
    bufp->fullIData(oldp+280,(vlSelf->tb_ofdm_compare__DOT__i),32);
    bufp->fullIData(oldp+281,(vlSelf->tb_ofdm_compare__DOT__seed),32);
    bufp->fullIData(oldp+282,(vlSelf->tb_ofdm_compare__DOT__fd),32);
    bufp->fullIData(oldp+283,(vlSelf->tb_ofdm_compare__DOT__phase),32);
    bufp->fullCData(oldp+284,((3U & vlSelf->tb_ofdm_compare__DOT__mode)),2);
    bufp->fullSData(oldp+285,((0xffffU & vlSelf->tb_ofdm_compare__DOT__offset)),16);
    bufp->fullCData(oldp+286,((7U & vlSelf->tb_ofdm_compare__DOT__count)),3);
    bufp->fullBit(oldp+287,((4U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tstate))));
    bufp->fullBit(oldp+288,((5U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))));
    bufp->fullSData(oldp+289,(vlSelf->tb_ofdm_compare__DOT__tx_len),16);
    bufp->fullIData(oldp+290,(vlSelf->tb_ofdm_compare__DOT__txr_rdata),32);
    bufp->fullIData(oldp+291,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__bits),32);
    bufp->fullIData(oldp+292,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__errors),32);
    bufp->fullIData(oldp+293,(vlSelf->tb_ofdm_compare__DOT__tx_cyc),32);
    bufp->fullIData(oldp+294,(vlSelf->tb_ofdm_compare__DOT__rx_cyc),32);
    bufp->fullIData(oldp+295,(vlSelf->tb_ofdm_compare__DOT__clip_tx),32);
    bufp->fullIData(oldp+296,(vlSelf->tb_ofdm_compare__DOT__clip_rx),32);
    bufp->fullBit(oldp+297,((0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tstate))));
    bufp->fullBit(oldp+298,((0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))));
    bufp->fullCData(oldp+299,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tstate),3);
    bufp->fullCData(oldp+300,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate),3);
    bufp->fullBit(oldp+301,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__idle));
    bufp->fullCData(oldp+302,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__tp),2);
    bufp->fullWData(oldp+303,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_rdata),80);
    bufp->fullBit(oldp+306,(vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__ref_bit_ram__a_we));
    bufp->fullBit(oldp+307,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__map_valid));
    bufp->fullCData(oldp+308,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__prbs_data),2);
    bufp->fullCData(oldp+309,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__ref_rdata),2);
    bufp->fullSData(oldp+310,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__idx),12);
    bufp->fullSData(oldp+311,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__map_index),12);
    bufp->fullSData(oldp+312,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__idx),12);
    bufp->fullQData(oldp+313,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__map_data),48);
    bufp->fullBit(oldp+315,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__fill_done));
    bufp->fullBit(oldp+316,((3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state))));
    bufp->fullBit(oldp+317,((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state))));
    bufp->fullSData(oldp+318,((0x1fffU & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__ptr))),13);
    bufp->fullIData(oldp+319,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rx_rdata),32);
    bufp->fullSData(oldp+320,((((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__m) 
                                << 5U) | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__n))),12);
    bufp->fullQData(oldp+321,((((QData)((IData)((0xfU 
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
    bufp->fullBit(oldp+323,((4U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state))));
    bufp->fullBit(oldp+324,(((3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state)) 
                             & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__t_sv))));
    bufp->fullBit(oldp+325,((4U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state))));
    bufp->fullBit(oldp+326,(((3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state)) 
                             & (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__r_sv))));
    bufp->fullSData(oldp+327,((((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row) 
                                << 5U) | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__col))),12);
    bufp->fullSData(oldp+328,((((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row) 
                                << 5U) | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__col))),12);
    bufp->fullQData(oldp+329,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem
                              [vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt]),48);
    bufp->fullQData(oldp+331,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__grid_a),48);
    bufp->fullQData(oldp+333,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__grid_b),48);
    bufp->fullBit(oldp+335,((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state))));
    bufp->fullBit(oldp+336,(((0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate)) 
                             & (0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state)))));
    bufp->fullBit(oldp+337,(((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state)) 
                             & (0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row)))));
    bufp->fullBit(oldp+338,(((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state)) 
                             & (0x7fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row)))));
    bufp->fullBit(oldp+339,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__t_sv));
    bufp->fullBit(oldp+340,((3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state))));
    bufp->fullBit(oldp+341,((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state))));
    bufp->fullBit(oldp+342,(((0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state)) 
                             & (0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate)))));
    bufp->fullBit(oldp+343,(((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state)) 
                             & (0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row)))));
    bufp->fullBit(oldp+344,(((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state)) 
                             & (0x7fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row)))));
    bufp->fullBit(oldp+345,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__r_sv));
    bufp->fullBit(oldp+346,((3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state))));
    bufp->fullBit(oldp+347,((0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))));
    bufp->fullBit(oldp+348,(((0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))
                              ? (2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state))
                              : (2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state)))));
    bufp->fullBit(oldp+349,((0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state))));
    bufp->fullBit(oldp+350,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__f_ssof));
    bufp->fullBit(oldp+351,(((0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))
                              ? ((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state)) 
                                 & (0x7fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row)))
                              : ((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state)) 
                                 & (0x7fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row))))));
    bufp->fullBit(oldp+352,((4U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state))));
    bufp->fullBit(oldp+353,(((0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))
                              ? (3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state))
                              : (3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state)))));
    bufp->fullBit(oldp+354,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__fft_sat));
    bufp->fullBit(oldp+355,((6U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state))));
    bufp->fullBit(oldp+356,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__eq_we));
    bufp->fullSData(oldp+357,((((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__row) 
                                << 5U) | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__col))),12);
    bufp->fullSData(oldp+358,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__eq_waddr),12);
    bufp->fullQData(oldp+359,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__eq_wdata),48);
    bufp->fullBit(oldp+361,((3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))));
    bufp->fullSData(oldp+362,(((0xfe0U & (((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j) 
                                           - (IData)(0x10U)) 
                                          << 5U)) | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__n))),12);
    bufp->fullBit(oldp+363,((1U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tstate))));
    bufp->fullBit(oldp+364,((1U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))));
    bufp->fullBit(oldp+365,((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state))));
    bufp->fullBit(oldp+366,(((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state)) 
                             & ((0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__n)) 
                                & (0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j))))));
    bufp->fullBit(oldp+367,(((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state)) 
                             & ((0x1fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__n)) 
                                & (0x8fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j))))));
    bufp->fullBit(oldp+368,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__q_valid));
    bufp->fullBit(oldp+369,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__q_eof));
    bufp->fullBit(oldp+370,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__q_clip));
    bufp->fullIData(oldp+371,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__q_data),32);
    bufp->fullBit(oldp+372,((3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__state))));
    bufp->fullBit(oldp+373,((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__state))));
    bufp->fullCData(oldp+374,(((2U & ((IData)((vlSelf->tb_ofdm_compare__DOT__dut__DOT__grid_b 
                                               >> 0x2fU)) 
                                      << 1U)) | (1U 
                                                 & (IData)(
                                                           (vlSelf->tb_ofdm_compare__DOT__dut__DOT__grid_b 
                                                            >> 0x17U))))),2);
    bufp->fullBit(oldp+375,(vlSelf->tb_ofdm_compare__DOT__clk));
    bufp->fullIData(oldp+376,(vlSelf->tb_ofdm_compare__DOT____Vcellinp__dut__rxw_wdata),32);
    bufp->fullWData(oldp+377,(vlSelf->tb_ofdm_compare__DOT____Vcellinp__dut__csi_wdata),80);
    bufp->fullBit(oldp+380,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__go_tx));
    bufp->fullBit(oldp+381,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__go_rx));
    bufp->fullBit(oldp+382,((((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT____VdfgTmp_h833f2c5f__0) 
                              & (0U == (3U & vlSelf->tb_ofdm_compare__DOT__mode))) 
                             | ((3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate)) 
                                & (6U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state))))));
}
