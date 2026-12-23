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
    tracep->declBus(c+525,0,"M",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+526,0,"N",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+527,0,"CP",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+528,0,"LDATA",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+529,0,"LRX",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+530,0,"AW_TX",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+530,0,"AW_RX",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+516,0,"clk",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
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
    tracep->declBus(c+525,0,"M",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+526,0,"N",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+527,0,"LCP",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+516,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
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
    tracep->declBus(c+517,0,"rxw_wdata",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+3,0,"rx_start",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+284,0,"rx_mode",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+285,0,"rx_timing",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->declBit(c+298,0,"rx_busy",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+288,0,"rx_done",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+5,0,"csi_we",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+8,0,"csi_idx",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declArray(c+518,0,"csi_wdata",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 79,0);
    tracep->declBus(c+286,0,"csi_count",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+291,0,"bits_checked",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+292,0,"bit_errors",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+293,0,"tx_cycles",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+294,0,"rx_cycles",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+295,0,"clip_tx",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+296,0,"clip_rx",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+531,0,"MN",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+528,0,"LDATA",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+529,0,"LRX",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+532,0,"GW",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+533,0,"T_IDLE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+534,0,"T_FILL",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+535,0,"T_XFORM",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+536,0,"T_SEND",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+537,0,"T_DONE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+533,0,"R_IDLE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+534,0,"R_CP",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+535,0,"R_XFORM",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+536,0,"R_EQ",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+537,0,"R_DECIDE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+538,0,"R_DONE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+299,0,"tstate",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+300,0,"rstate",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+301,0,"idle",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+521,0,"go_tx",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+522,0,"go_rx",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+302,0,"eq_tap",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declArray(c+303,0,"tap_rdata",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 79,0);
    tracep->declBit(c+306,0,"prbs_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+539,0,"prbs_ready",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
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
    tracep->declBit(c+540,0,"t_inv",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+335,0,"t_mv",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+336,0,"t_mr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+337,0,"t_msof",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+338,0,"t_meof",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+339,0,"t_sv",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+340,0,"t_sr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+541,0,"r_inv",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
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
    tracep->declBit(c+539,0,"cp_ready",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+366,0,"cp_sof",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+367,0,"cp_eof",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+368,0,"q_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+369,0,"q_eof",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+370,0,"q_clip",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+333,0,"cp_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBus(c+371,0,"q_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+372,0,"dm_done",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+373,0,"dm_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+539,0,"dm_ready",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+374,0,"dm_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+312,0,"dm_index",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBit(c+523,0,"dm_start",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->pushPrefix("grid_ram", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+531,0,"DEPTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+542,0,"WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+516,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+375,0,"a_we",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+376,0,"a_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+377,0,"a_wdata",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declQuad(c+331,0,"a_rdata",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBus(c+379,0,"b_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+333,0,"b_rdata",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->popPrefix();
    tracep->pushPrefix("ref_bit_ram", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+531,0,"DEPTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+543,0,"WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+516,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+306,0,"a_we",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+310,0,"a_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+308,0,"a_wdata",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+380,0,"a_rdata",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+312,0,"b_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+309,0,"b_rdata",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->popPrefix();
    tracep->pushPrefix("rx_ram", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+529,0,"DEPTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+526,0,"WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+516,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+4,0,"a_we",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+7,0,"a_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 12,0);
    tracep->declBus(c+517,0,"a_wdata",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+381,0,"a_rdata",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+318,0,"b_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 12,0);
    tracep->declBus(c+319,0,"b_rdata",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("tap_ram", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+544,0,"DEPTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+545,0,"WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+516,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+5,0,"a_we",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+8,0,"a_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declArray(c+518,0,"a_wdata",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 79,0);
    tracep->declArray(c+382,0,"a_rdata",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 79,0);
    tracep->declBus(c+302,0,"b_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declArray(c+303,0,"b_rdata",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 79,0);
    tracep->pushPrefix("mem", VerilatedTracePrefixType::ARRAY_UNPACKED);
    for (int i = 0; i < 4; ++i) {
        tracep->declArray(c+385+i*3,0,"",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, true,(i+0), 79,0);
    }
    tracep->popPrefix();
    tracep->popPrefix();
    tracep->pushPrefix("tx_ram", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+528,0,"DEPTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+526,0,"WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+516,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+368,0,"a_we",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+397,0,"a_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 12,0);
    tracep->declBus(c+371,0,"a_wdata",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+398,0,"a_rdata",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+6,0,"b_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 12,0);
    tracep->declBus(c+290,0,"b_rdata",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("u_arb", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBit(c+298,0,"sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+540,0,"c0_inverse",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+335,0,"c0_m_valid",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+336,0,"c0_m_ready",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+331,0,"c0_m_data",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+337,0,"c0_m_sof",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+338,0,"c0_m_eof",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+339,0,"c0_s_valid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+340,0,"c0_s_ready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+329,0,"c0_s_data",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+541,0,"c1_inverse",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+341,0,"c1_m_valid",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+342,0,"c1_m_ready",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+331,0,"c1_m_data",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+343,0,"c1_m_sof",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+344,0,"c1_m_eof",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+345,0,"c1_s_valid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+346,0,"c1_s_ready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+329,0,"c1_s_data",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+347,0,"f_inverse",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+348,0,"f_s_valid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+349,0,"f_s_ready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+331,0,"f_s_data",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+350,0,"f_s_sof",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+351,0,"f_s_eof",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+352,0,"f_m_valid",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+353,0,"f_m_ready",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+329,0,"f_m_data",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->popPrefix();
    tracep->pushPrefix("u_ber", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+531,0,"MN",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+516,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+1,0,"rst",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+521,0,"clear",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+373,0,"s_valid",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+539,0,"s_ready",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+374,0,"s_data",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+312,0,"s_index",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+312,0,"ref_raddr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+309,0,"ref_rdata",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBit(c+546,0,"inject_err",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+539,0,"frame_ok",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+291,0,"bits_checked",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+292,0,"bit_errors",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+399,0,"pending",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+400,0,"got",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+291,0,"bits",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+292,0,"errors",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+401,0,"diff",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+402,0,"wrong",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->popPrefix();
    tracep->pushPrefix("u_cp", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+525,0,"M",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+526,0,"N",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+527,0,"LCP",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+516,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+1,0,"rst",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+403,0,"start",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+404,0,"busy",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+405,0,"done",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+362,0,"g_raddr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+333,0,"g_rdata",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+365,0,"m_valid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+539,0,"m_ready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+333,0,"m_data",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+366,0,"m_sof",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+367,0,"m_eof",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+547,0,"JW",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+548,0,"IDLE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+549,0,"ADDR",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+550,0,"SEND",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+551,0,"DONE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+406,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+407,0,"n",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+408,0,"j",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+409,0,"shifted",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBit(c+410,0,"last_j",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("u_cpr", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+525,0,"M",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+526,0,"N",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+527,0,"LCP",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+530,0,"AW",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+516,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+1,0,"rst",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+522,0,"start",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+411,0,"busy",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+316,0,"done",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+285,0,"data_start",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->declBus(c+318,0,"r_raddr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 12,0);
    tracep->declBus(c+319,0,"r_rdata",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+317,0,"g_we",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+320,0,"g_waddr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+321,0,"g_wdata",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBus(c+548,0,"IDLE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+549,0,"READ",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+550,0,"WRITE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+551,0,"DONE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+412,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+413,0,"m",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 6,0);
    tracep->declBus(c+414,0,"n",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+415,0,"ptr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->popPrefix();
    tracep->pushPrefix("u_demap", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+531,0,"MN",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+516,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+1,0,"rst",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+523,0,"start",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+416,0,"busy",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+372,0,"done",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+312,0,"g_raddr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+333,0,"g_rdata",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+373,0,"m_valid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+539,0,"m_ready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+374,0,"m_data",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+312,0,"m_index",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBit(c+417,0,"m_sof",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+418,0,"m_eof",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+548,0,"IDLE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+549,0,"ADDR",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+550,0,"SEND",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+551,0,"DONE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+419,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+312,0,"idx",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->popPrefix();
    tracep->pushPrefix("u_eq", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+525,0,"M",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+526,0,"N",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+527,0,"LCP",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+516,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+1,0,"rst",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+524,0,"start",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+420,0,"busy",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+355,0,"done",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+286,0,"tap_count",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+302,0,"tap_raddr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declArray(c+303,0,"tap_rdata",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 79,0);
    tracep->declBus(c+357,0,"g_raddr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+333,0,"g_rdata",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+356,0,"g_we",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+358,0,"g_waddr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+359,0,"g_wdata",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBus(c+552,0,"L",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+533,0,"IDLE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+534,0,"TAP_RD",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+535,0,"NCO_GO",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+536,0,"NCO_WAIT",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+537,0,"ACC",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+538,0,"APPLY",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+553,0,"DONE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+421,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+422,0,"row",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 6,0);
    tracep->declBus(c+423,0,"col",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+302,0,"tp",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBit(c+424,0,"nco_en",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+425,0,"nco_ph",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+426,0,"yr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 23,0);
    tracep->declBus(c+427,0,"yi",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 23,0);
    tracep->declBus(c+428,0,"gi",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->declBus(c+429,0,"gq",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->declBus(c+430,0,"hr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 23,0);
    tracep->declBus(c+431,0,"hi",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 23,0);
    tracep->declBit(c+432,0,"nco_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+433,0,"nco_cos",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 17,0);
    tracep->declBus(c+434,0,"nco_sin",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 17,0);
    tracep->declBus(c+435,0,"t_mid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->declBus(c+436,0,"t_delay",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->declBus(c+437,0,"t_pinc",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+438,0,"t_gi",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->declBus(c+439,0,"t_gq",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->declBus(c+440,0,"ph_dopp",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+441,0,"ph_del",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declQuad(c+442,0,"h_re_p",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 35,0);
    tracep->declQuad(c+444,0,"h_im_p",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 35,0);
    tracep->declQuad(c+446,0,"x_re_p",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declQuad(c+448,0,"x_im_p",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declQuad(c+450,0,"sat24__Vstatic__s",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->popPrefix();
    tracep->pushPrefix("u_fft", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+525,0,"N",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+516,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+1,0,"rst",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+347,0,"inverse",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+348,0,"s_valid",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+349,0,"s_ready",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+331,0,"s_data",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+350,0,"s_sof",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+351,0,"s_eof",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+352,0,"m_valid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+353,0,"m_ready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+329,0,"m_data",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+452,0,"m_sof",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+453,0,"m_eof",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+354,0,"sat_pulse",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+552,0,"L",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+533,0,"LOAD",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+534,0,"RD",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+535,0,"MUL",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+536,0,"ADD",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+537,0,"OUT",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+454,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+455,0,"cnt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 6,0);
    tracep->declBus(c+456,0,"stage",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBit(c+457,0,"scaling",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+458,0,"inv",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+459,0,"bitrev__Vstatic__i",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INTEGER, false,-1, 31,0);
    tracep->declQuad(c+460,0,"rs__Vstatic__q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+462,0,"rs__Vstatic__half",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+463,0,"rs__Vstatic__rest",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+464,0,"half",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 6,0);
    tracep->declBus(c+465,0,"pos",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 6,0);
    tracep->declBus(c+466,0,"ia",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 6,0);
    tracep->declBus(c+467,0,"ib",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 6,0);
    tracep->declBus(c+468,0,"k",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 5,0);
    tracep->declBus(c+469,0,"cos_k",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 17,0);
    tracep->declBus(c+470,0,"sin_k",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 17,0);
    tracep->declBus(c+471,0,"ar",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 23,0);
    tracep->declBus(c+472,0,"ai",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 23,0);
    tracep->declBus(c+473,0,"br",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 23,0);
    tracep->declBus(c+474,0,"bi",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 23,0);
    tracep->declBus(c+475,0,"wr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 17,0);
    tracep->declBus(c+476,0,"wi",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 17,0);
    tracep->declQuad(c+477,0,"p_rr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 41,0);
    tracep->declQuad(c+479,0,"p_ii",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 41,0);
    tracep->declQuad(c+481,0,"p_ri",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 41,0);
    tracep->declQuad(c+483,0,"p_ir",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 41,0);
    tracep->declBus(c+485,0,"tr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 24,0);
    tracep->declBus(c+486,0,"ti",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 24,0);
    tracep->declBus(c+487,0,"trv",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 23,0);
    tracep->declBus(c+488,0,"tiv",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 23,0);
    tracep->declBit(c+489,0,"shift",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+490,0,"xr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 24,0);
    tracep->declBus(c+491,0,"xi",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 24,0);
    tracep->declBus(c+492,0,"yr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 24,0);
    tracep->declBus(c+493,0,"yi",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 24,0);
    tracep->declBit(c+494,0,"last_word",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+495,0,"last_bfly",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+496,0,"widx",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 6,0);
    tracep->popPrefix();
    tracep->pushPrefix("u_map", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+531,0,"MN",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+516,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+1,0,"rst",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+306,0,"s_valid",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+539,0,"s_ready",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+308,0,"s_data",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+310,0,"s_index",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBit(c+307,0,"m_valid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+539,0,"m_ready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+313,0,"m_data",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBus(c+311,0,"m_index",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->popPrefix();
    tracep->pushPrefix("u_ofdm_rx", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+525,0,"M",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+526,0,"N",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+541,0,"INVERSE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 0,0);
    tracep->declBit(c+516,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+1,0,"rst",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+497,0,"start",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+498,0,"busy",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+325,0,"done",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+326,0,"g_we",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+328,0,"g_addr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+329,0,"g_wdata",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declQuad(c+331,0,"g_rdata",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+541,0,"inverse",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+341,0,"m_valid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+342,0,"m_ready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+331,0,"m_data",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+343,0,"m_sof",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+344,0,"m_eof",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+345,0,"s_valid",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+346,0,"s_ready",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+329,0,"s_data",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBus(c+533,0,"IDLE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+534,0,"ADDR",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+535,0,"SEND",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+536,0,"RECV",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+537,0,"DONE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+499,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+500,0,"row",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 6,0);
    tracep->declBus(c+501,0,"col",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->popPrefix();
    tracep->pushPrefix("u_ofdm_tx", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+525,0,"M",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+526,0,"N",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+540,0,"INVERSE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 0,0);
    tracep->declBit(c+516,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+1,0,"rst",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+315,0,"start",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+502,0,"busy",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+323,0,"done",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+324,0,"g_we",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+327,0,"g_addr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+329,0,"g_wdata",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declQuad(c+331,0,"g_rdata",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+540,0,"inverse",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+335,0,"m_valid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+336,0,"m_ready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+331,0,"m_data",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+337,0,"m_sof",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+338,0,"m_eof",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+339,0,"s_valid",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+340,0,"s_ready",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+329,0,"s_data",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBus(c+533,0,"IDLE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+534,0,"ADDR",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+535,0,"SEND",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+536,0,"RECV",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+537,0,"DONE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+503,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+504,0,"row",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 6,0);
    tracep->declBus(c+505,0,"col",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->popPrefix();
    tracep->pushPrefix("u_perf", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBit(c+516,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+1,0,"rst",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+521,0,"clear",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+297,0,"tx_busy",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+298,0,"rx_busy",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+370,0,"quant_clip",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+354,0,"fft_sat",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+293,0,"tx_cycles",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+294,0,"rx_cycles",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+295,0,"clip_tx",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+296,0,"clip_rx",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("u_prbs", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+525,0,"M",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+526,0,"N",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+516,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+1,0,"rst",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+521,0,"start",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+281,0,"seed",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+506,0,"busy",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+507,0,"done",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+306,0,"m_valid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+539,0,"m_ready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+308,0,"m_data",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBit(c+508,0,"m_sof",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+509,0,"m_eof",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+310,0,"m_index",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+531,0,"MN",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+510,0,"s",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+310,0,"idx",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+511,0,"s1",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("u_quant", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBit(c+516,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+1,0,"rst",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+365,0,"s_valid",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+539,0,"s_ready",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+333,0,"s_data",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 47,0);
    tracep->declBit(c+366,0,"s_sof",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+367,0,"s_eof",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+368,0,"m_valid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+539,0,"m_ready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+371,0,"m_data",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+512,0,"m_sof",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+369,0,"m_eof",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+370,0,"clip_pulse",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+513,0,"q16__Vstatic__r",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 20,0);
    tracep->declBus(c+514,0,"i",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 16,0);
    tracep->declBus(c+515,0,"q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 16,0);
    tracep->popPrefix();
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
    bufp->fullIData(oldp+525,(0x80U),32);
    bufp->fullIData(oldp+526,(0x20U),32);
    bufp->fullIData(oldp+527,(0x10U),32);
    bufp->fullIData(oldp+528,(0x1200U),32);
    bufp->fullIData(oldp+529,(0x1220U),32);
    bufp->fullIData(oldp+530,(0xdU),32);
    bufp->fullIData(oldp+531,(0x1000U),32);
    bufp->fullIData(oldp+532,(0xcU),32);
    bufp->fullCData(oldp+533,(0U),3);
    bufp->fullCData(oldp+534,(1U),3);
    bufp->fullCData(oldp+535,(2U),3);
    bufp->fullCData(oldp+536,(3U),3);
    bufp->fullCData(oldp+537,(4U),3);
    bufp->fullCData(oldp+538,(5U),3);
    bufp->fullBit(oldp+539,(1U));
    bufp->fullBit(oldp+540,(1U));
    bufp->fullBit(oldp+541,(0U));
    bufp->fullIData(oldp+542,(0x30U),32);
    bufp->fullIData(oldp+543,(2U),32);
    bufp->fullIData(oldp+544,(4U),32);
    bufp->fullIData(oldp+545,(0x50U),32);
    bufp->fullBit(oldp+546,(0U));
    bufp->fullIData(oldp+547,(8U),32);
    bufp->fullCData(oldp+548,(0U),2);
    bufp->fullCData(oldp+549,(1U),2);
    bufp->fullCData(oldp+550,(2U),2);
    bufp->fullCData(oldp+551,(3U),2);
    bufp->fullIData(oldp+552,(7U),32);
    bufp->fullCData(oldp+553,(6U),3);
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
    bufp->fullBit(oldp+375,(vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__grid_ram__a_we));
    bufp->fullSData(oldp+376,(vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__grid_ram__a_addr),12);
    bufp->fullQData(oldp+377,(vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__grid_ram__a_wdata),48);
    bufp->fullSData(oldp+379,(((3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))
                                ? (((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__row) 
                                    << 5U) | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__col))
                                : ((0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate))
                                    ? (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__idx)
                                    : ((0xfe0U & (((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j) 
                                                   - (IData)(0x10U)) 
                                                  << 5U)) 
                                       | (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__n))))),12);
    bufp->fullCData(oldp+380,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__ref_bit_ram__DOT__a_rdata),2);
    bufp->fullIData(oldp+381,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rx_ram__DOT__a_rdata),32);
    bufp->fullWData(oldp+382,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__a_rdata),80);
    bufp->fullWData(oldp+385,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem[0]),80);
    bufp->fullWData(oldp+388,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem[1]),80);
    bufp->fullWData(oldp+391,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem[2]),80);
    bufp->fullWData(oldp+394,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem[3]),80);
    bufp->fullSData(oldp+397,((0x1fffU & (IData)(vlSelf->tb_ofdm_compare__DOT__tx_len))),13);
    bufp->fullIData(oldp+398,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tx_ram__DOT__a_rdata),32);
    bufp->fullBit(oldp+399,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__pending));
    bufp->fullCData(oldp+400,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__got),2);
    bufp->fullCData(oldp+401,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__diff),2);
    bufp->fullCData(oldp+402,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__wrong),2);
    bufp->fullBit(oldp+403,(((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__tstate)) 
                             & (4U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state)))));
    bufp->fullBit(oldp+404,((0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state))));
    bufp->fullBit(oldp+405,((3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state))));
    bufp->fullCData(oldp+406,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state),2);
    bufp->fullCData(oldp+407,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__n),5);
    bufp->fullCData(oldp+408,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j),8);
    bufp->fullCData(oldp+409,((0xffU & ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j) 
                                        - (IData)(0x10U)))),8);
    bufp->fullBit(oldp+410,((0x8fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j))));
    bufp->fullBit(oldp+411,((0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state))));
    bufp->fullCData(oldp+412,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state),2);
    bufp->fullCData(oldp+413,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__m),7);
    bufp->fullCData(oldp+414,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__n),5);
    bufp->fullSData(oldp+415,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__ptr),16);
    bufp->fullBit(oldp+416,((0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__state))));
    bufp->fullBit(oldp+417,(((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__state)) 
                             & (0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__idx)))));
    bufp->fullBit(oldp+418,(((2U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__state)) 
                             & (0xfffU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__idx)))));
    bufp->fullCData(oldp+419,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__state),2);
    bufp->fullBit(oldp+420,((0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state))));
    bufp->fullCData(oldp+421,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state),3);
    bufp->fullCData(oldp+422,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__row),7);
    bufp->fullCData(oldp+423,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__col),5);
    bufp->fullBit(oldp+424,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_en));
    bufp->fullIData(oldp+425,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_ph),32);
    bufp->fullIData(oldp+426,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__yr),24);
    bufp->fullIData(oldp+427,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__yi),24);
    bufp->fullSData(oldp+428,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__gi),16);
    bufp->fullSData(oldp+429,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__gq),16);
    bufp->fullIData(oldp+430,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hr),24);
    bufp->fullIData(oldp+431,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hi),24);
    bufp->fullBit(oldp+432,((1U & ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__v) 
                                   >> 3U))));
    bufp->fullIData(oldp+433,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_cos),18);
    bufp->fullIData(oldp+434,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_sin),18);
    bufp->fullSData(oldp+435,((0xffffU & ((IData)(0x50U) 
                                          + ((IData)(0x90U) 
                                             * (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__col))))),16);
    bufp->fullSData(oldp+436,((0xffffU & vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_rdata[0U])),16);
    bufp->fullIData(oldp+437,(((vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_rdata[1U] 
                                << 0x10U) | (vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_rdata[0U] 
                                             >> 0x10U))),32);
    bufp->fullSData(oldp+438,((vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_rdata[1U] 
                               >> 0x10U)),16);
    bufp->fullSData(oldp+439,((0xffffU & vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_rdata[2U])),16);
    bufp->fullIData(oldp+440,(VL_MULS_III(32, ((vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_rdata[1U] 
                                                << 0x10U) 
                                               | (vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_rdata[0U] 
                                                  >> 0x10U)), 
                                          (0xffffU 
                                           & ((IData)(0x50U) 
                                              + ((IData)(0x90U) 
                                                 * (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__col)))))),32);
    bufp->fullIData(oldp+441,(VL_SHIFTL_III(32,32,32, 
                                            ((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__row) 
                                             * (0xffffU 
                                                & vlSelf->tb_ofdm_compare__DOT__dut__DOT__tap_rdata[0U])), 0x19U)),32);
    bufp->fullQData(oldp+442,((0xfffffffffULL & (VL_MULS_QQQ(36, 
                                                             (0xfffffffffULL 
                                                              & VL_EXTENDS_QI(36,16, (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__gi))), 
                                                             (0xfffffffffULL 
                                                              & VL_EXTENDS_QI(36,18, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_cos))) 
                                                 - 
                                                 VL_MULS_QQQ(36, 
                                                             (0xfffffffffULL 
                                                              & VL_EXTENDS_QI(36,16, (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__gq))), 
                                                             (0xfffffffffULL 
                                                              & VL_EXTENDS_QI(36,18, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_sin)))))),36);
    bufp->fullQData(oldp+444,((0xfffffffffULL & (VL_MULS_QQQ(36, 
                                                             (0xfffffffffULL 
                                                              & VL_EXTENDS_QI(36,16, (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__gi))), 
                                                             (0xfffffffffULL 
                                                              & VL_EXTENDS_QI(36,18, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_sin))) 
                                                 + 
                                                 VL_MULS_QQQ(36, 
                                                             (0xfffffffffULL 
                                                              & VL_EXTENDS_QI(36,16, (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__gq))), 
                                                             (0xfffffffffULL 
                                                              & VL_EXTENDS_QI(36,18, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_cos)))))),36);
    bufp->fullQData(oldp+446,((0xffffffffffffULL & 
                               (VL_MULS_QQQ(48, (0xffffffffffffULL 
                                                 & VL_EXTENDS_QI(48,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__yr)), 
                                            (0xffffffffffffULL 
                                             & VL_EXTENDS_QI(48,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hr))) 
                                + VL_MULS_QQQ(48, (0xffffffffffffULL 
                                                   & VL_EXTENDS_QI(48,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__yi)), 
                                              (0xffffffffffffULL 
                                               & VL_EXTENDS_QI(48,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hi)))))),48);
    bufp->fullQData(oldp+448,((0xffffffffffffULL & 
                               (VL_MULS_QQQ(48, (0xffffffffffffULL 
                                                 & VL_EXTENDS_QI(48,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__yi)), 
                                            (0xffffffffffffULL 
                                             & VL_EXTENDS_QI(48,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hr))) 
                                - VL_MULS_QQQ(48, (0xffffffffffffULL 
                                                   & VL_EXTENDS_QI(48,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__yr)), 
                                              (0xffffffffffffULL 
                                               & VL_EXTENDS_QI(48,24, vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hi)))))),48);
    bufp->fullQData(oldp+450,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__sat24__Vstatic__s),48);
    bufp->fullBit(oldp+452,(((4U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state)) 
                             & (0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt)))));
    bufp->fullBit(oldp+453,(((4U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state)) 
                             & (0x7fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt)))));
    bufp->fullCData(oldp+454,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state),3);
    bufp->fullCData(oldp+455,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt),7);
    bufp->fullCData(oldp+456,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__stage),4);
    bufp->fullBit(oldp+457,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__scaling));
    bufp->fullBit(oldp+458,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__inv));
    bufp->fullIData(oldp+459,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bitrev__Vstatic__i),32);
    bufp->fullQData(oldp+460,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q),48);
    bufp->fullBit(oldp+462,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__half));
    bufp->fullBit(oldp+463,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__rest));
    bufp->fullCData(oldp+464,((0x7fU & ((IData)(1U) 
                                        << (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__stage)))),7);
    bufp->fullCData(oldp+465,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__pos),7);
    bufp->fullCData(oldp+466,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ia),7);
    bufp->fullCData(oldp+467,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ib),7);
    bufp->fullCData(oldp+468,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__k),6);
    bufp->fullIData(oldp+469,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cos_k),18);
    bufp->fullIData(oldp+470,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__sin_k),18);
    bufp->fullIData(oldp+471,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ar),24);
    bufp->fullIData(oldp+472,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ai),24);
    bufp->fullIData(oldp+473,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__br),24);
    bufp->fullIData(oldp+474,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bi),24);
    bufp->fullIData(oldp+475,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__wr),18);
    bufp->fullIData(oldp+476,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__wi),18);
    bufp->fullQData(oldp+477,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__p_rr),42);
    bufp->fullQData(oldp+479,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__p_ii),42);
    bufp->fullQData(oldp+481,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__p_ri),42);
    bufp->fullQData(oldp+483,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__p_ir),42);
    bufp->fullIData(oldp+485,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__tr),25);
    bufp->fullIData(oldp+486,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ti),25);
    bufp->fullIData(oldp+487,((0xffffffU & vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__tr)),24);
    bufp->fullIData(oldp+488,((0xffffffU & vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ti)),24);
    bufp->fullBit(oldp+489,((3U > (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__stage))));
    bufp->fullIData(oldp+490,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__xr),25);
    bufp->fullIData(oldp+491,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__xi),25);
    bufp->fullIData(oldp+492,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__yr),25);
    bufp->fullIData(oldp+493,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__yi),25);
    bufp->fullBit(oldp+494,((0x7fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt))));
    bufp->fullBit(oldp+495,((0x3fU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt))));
    bufp->fullCData(oldp+496,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__widx),7);
    bufp->fullBit(oldp+497,(((1U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate)) 
                             & (3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state)))));
    bufp->fullBit(oldp+498,((0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state))));
    bufp->fullCData(oldp+499,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state),3);
    bufp->fullCData(oldp+500,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row),7);
    bufp->fullCData(oldp+501,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__col),5);
    bufp->fullBit(oldp+502,((0U != (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state))));
    bufp->fullCData(oldp+503,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state),3);
    bufp->fullCData(oldp+504,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row),7);
    bufp->fullCData(oldp+505,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__col),5);
    bufp->fullBit(oldp+506,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__busy));
    bufp->fullBit(oldp+507,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__done));
    bufp->fullBit(oldp+508,(((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__ref_bit_ram__a_we) 
                             & (0U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__idx)))));
    bufp->fullBit(oldp+509,(((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT____Vcellinp__ref_bit_ram__a_we) 
                             & (0xfffU == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__idx)))));
    bufp->fullIData(oldp+510,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__s),32);
    bufp->fullIData(oldp+511,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__s1),32);
    bufp->fullBit(oldp+512,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__m_sof));
    bufp->fullIData(oldp+513,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__Vstatic__r),21);
    bufp->fullIData(oldp+514,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__i),17);
    bufp->fullIData(oldp+515,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q),17);
    bufp->fullBit(oldp+516,(vlSelf->tb_ofdm_compare__DOT__clk));
    bufp->fullIData(oldp+517,(vlSelf->tb_ofdm_compare__DOT____Vcellinp__dut__rxw_wdata),32);
    bufp->fullWData(oldp+518,(vlSelf->tb_ofdm_compare__DOT____Vcellinp__dut__csi_wdata),80);
    bufp->fullBit(oldp+521,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__go_tx));
    bufp->fullBit(oldp+522,(vlSelf->tb_ofdm_compare__DOT__dut__DOT__go_rx));
    bufp->fullBit(oldp+523,((((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT____VdfgTmp_h833f2c5f__0) 
                              & (0U == (3U & vlSelf->tb_ofdm_compare__DOT__mode))) 
                             | ((3U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__rstate)) 
                                & (6U == (IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state))))));
    bufp->fullBit(oldp+524,(((IData)(vlSelf->tb_ofdm_compare__DOT__dut__DOT____VdfgTmp_h833f2c5f__0) 
                             & (1U == (3U & vlSelf->tb_ofdm_compare__DOT__mode)))));
}
