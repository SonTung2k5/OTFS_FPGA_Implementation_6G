// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_ofdm_compare.h for the primary calling header

#include "Vtb_ofdm_compare__pch.h"
#include "Vtb_ofdm_compare__Syms.h"
#include "Vtb_ofdm_compare___024root.h"

void Vtb_ofdm_compare___024root___ctor_var_reset(Vtb_ofdm_compare___024root* vlSelf);

Vtb_ofdm_compare___024root::Vtb_ofdm_compare___024root(Vtb_ofdm_compare__Syms* symsp, const char* v__name)
    : VerilatedModule{v__name}
    , __VdlySched{*symsp->_vm_contextp__}
    , vlSymsp{symsp}
 {
    // Reset structure values
    Vtb_ofdm_compare___024root___ctor_var_reset(this);
}

void Vtb_ofdm_compare___024root::__Vconfigure(bool first) {
    if (false && first) {}  // Prevent unused
}

Vtb_ofdm_compare___024root::~Vtb_ofdm_compare___024root() {
}
