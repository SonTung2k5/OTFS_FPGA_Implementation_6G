// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vtb_ofdm_compare__pch.h"
#include "verilated_fst_c.h"

//============================================================
// Constructors

Vtb_ofdm_compare::Vtb_ofdm_compare(VerilatedContext* _vcontextp__, const char* _vcname__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vtb_ofdm_compare__Syms(contextp(), _vcname__, this)}
    , rootp{&(vlSymsp->TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
}

Vtb_ofdm_compare::Vtb_ofdm_compare(const char* _vcname__)
    : Vtb_ofdm_compare(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vtb_ofdm_compare::~Vtb_ofdm_compare() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vtb_ofdm_compare___024root___eval_debug_assertions(Vtb_ofdm_compare___024root* vlSelf);
#endif  // VL_DEBUG
void Vtb_ofdm_compare___024root___eval_static(Vtb_ofdm_compare___024root* vlSelf);
void Vtb_ofdm_compare___024root___eval_initial(Vtb_ofdm_compare___024root* vlSelf);
void Vtb_ofdm_compare___024root___eval_settle(Vtb_ofdm_compare___024root* vlSelf);
void Vtb_ofdm_compare___024root___eval(Vtb_ofdm_compare___024root* vlSelf);

void Vtb_ofdm_compare::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vtb_ofdm_compare::eval_step\n"); );
#ifdef VL_DEBUG
    // Debug assertions
    Vtb_ofdm_compare___024root___eval_debug_assertions(&(vlSymsp->TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_activity = true;
    vlSymsp->__Vm_deleter.deleteAll();
    if (VL_UNLIKELY(!vlSymsp->__Vm_didInit)) {
        vlSymsp->__Vm_didInit = true;
        VL_DEBUG_IF(VL_DBG_MSGF("+ Initial\n"););
        Vtb_ofdm_compare___024root___eval_static(&(vlSymsp->TOP));
        Vtb_ofdm_compare___024root___eval_initial(&(vlSymsp->TOP));
        Vtb_ofdm_compare___024root___eval_settle(&(vlSymsp->TOP));
    }
    VL_DEBUG_IF(VL_DBG_MSGF("+ Eval\n"););
    Vtb_ofdm_compare___024root___eval(&(vlSymsp->TOP));
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

void Vtb_ofdm_compare::eval_end_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+eval_end_step Vtb_ofdm_compare::eval_end_step\n"); );
#ifdef VM_TRACE
    // Tracing
    if (VL_UNLIKELY(vlSymsp->__Vm_dumping)) vlSymsp->_traceDump();
#endif  // VM_TRACE
}

//============================================================
// Events and timing
bool Vtb_ofdm_compare::eventsPending() { return !vlSymsp->TOP.__VdlySched.empty(); }

uint64_t Vtb_ofdm_compare::nextTimeSlot() { return vlSymsp->TOP.__VdlySched.nextTimeSlot(); }

//============================================================
// Utilities

const char* Vtb_ofdm_compare::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

void Vtb_ofdm_compare___024root___eval_final(Vtb_ofdm_compare___024root* vlSelf);

VL_ATTR_COLD void Vtb_ofdm_compare::final() {
    Vtb_ofdm_compare___024root___eval_final(&(vlSymsp->TOP));
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vtb_ofdm_compare::hierName() const { return vlSymsp->name(); }
const char* Vtb_ofdm_compare::modelName() const { return "Vtb_ofdm_compare"; }
unsigned Vtb_ofdm_compare::threads() const { return 1; }
void Vtb_ofdm_compare::prepareClone() const { contextp()->prepareClone(); }
void Vtb_ofdm_compare::atClone() const {
    contextp()->threadPoolpOnClone();
}
std::unique_ptr<VerilatedTraceConfig> Vtb_ofdm_compare::traceConfig() const {
    return std::unique_ptr<VerilatedTraceConfig>{new VerilatedTraceConfig{false, false, false}};
};

//============================================================
// Trace configuration

void Vtb_ofdm_compare___024root__trace_decl_types(VerilatedFst* tracep);

void Vtb_ofdm_compare___024root__trace_init_top(Vtb_ofdm_compare___024root* vlSelf, VerilatedFst* tracep);

VL_ATTR_COLD static void trace_init(void* voidSelf, VerilatedFst* tracep, uint32_t code) {
    // Callback from tracep->open()
    Vtb_ofdm_compare___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_ofdm_compare___024root*>(voidSelf);
    Vtb_ofdm_compare__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    if (!vlSymsp->_vm_contextp__->calcUnusedSigs()) {
        VL_FATAL_MT(__FILE__, __LINE__, __FILE__,
            "Turning on wave traces requires Verilated::traceEverOn(true) call before time 0.");
    }
    vlSymsp->__Vm_baseCode = code;
    tracep->pushPrefix(std::string{vlSymsp->name()}, VerilatedTracePrefixType::SCOPE_MODULE);
    Vtb_ofdm_compare___024root__trace_decl_types(tracep);
    Vtb_ofdm_compare___024root__trace_init_top(vlSelf, tracep);
    tracep->popPrefix();
}

VL_ATTR_COLD void Vtb_ofdm_compare___024root__trace_register(Vtb_ofdm_compare___024root* vlSelf, VerilatedFst* tracep);

VL_ATTR_COLD void Vtb_ofdm_compare::trace(VerilatedFstC* tfp, int levels, int options) {
    if (tfp->isOpen()) {
        vl_fatal(__FILE__, __LINE__, __FILE__,"'Vtb_ofdm_compare::trace()' shall not be called after 'VerilatedFstC::open()'.");
    }
    if (false && levels && options) {}  // Prevent unused
    tfp->spTrace()->addModel(this);
    tfp->spTrace()->addInitCb(&trace_init, &(vlSymsp->TOP));
    Vtb_ofdm_compare___024root__trace_register(&(vlSymsp->TOP), tfp->spTrace());
}
