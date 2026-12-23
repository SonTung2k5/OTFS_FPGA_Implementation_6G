// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_matrix.h for the primary calling header

#include "Vtb_matrix__pch.h"
#include "Vtb_matrix__Syms.h"
#include "Vtb_matrix___024root.h"

void Vtb_matrix___024root___ctor_var_reset(Vtb_matrix___024root* vlSelf);

Vtb_matrix___024root::Vtb_matrix___024root(Vtb_matrix__Syms* symsp, const char* v__name)
    : VerilatedModule{v__name}
    , __VdlySched{*symsp->_vm_contextp__}
    , vlSymsp{symsp}
 {
    // Reset structure values
    Vtb_matrix___024root___ctor_var_reset(this);
}

void Vtb_matrix___024root::__Vconfigure(bool first) {
    if (false && first) {}  // Prevent unused
}

Vtb_matrix___024root::~Vtb_matrix___024root() {
}
