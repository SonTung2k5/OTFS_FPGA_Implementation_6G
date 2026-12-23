// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_ofdm_compare.h for the primary calling header

#ifndef VERILATED_VTB_OFDM_COMPARE___024ROOT_H_
#define VERILATED_VTB_OFDM_COMPARE___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_ofdm_compare__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_ofdm_compare___024root final : public VerilatedModule {
  public:

    // DESIGN SPECIFIC STATE
    // Anonymous structures to workaround compiler member-count bugs
    struct {
        CData/*0:0*/ tb_ofdm_compare__DOT__clk;
        CData/*0:0*/ tb_ofdm_compare__DOT__rst;
        CData/*0:0*/ tb_ofdm_compare__DOT__tx_start;
        CData/*0:0*/ tb_ofdm_compare__DOT__rx_start;
        CData/*0:0*/ tb_ofdm_compare__DOT__rx_we;
        CData/*0:0*/ tb_ofdm_compare__DOT__csi_we;
        CData/*1:0*/ tb_ofdm_compare__DOT__idx;
        CData/*2:0*/ tb_ofdm_compare__DOT__dut__DOT__tstate;
        CData/*2:0*/ tb_ofdm_compare__DOT__dut__DOT__rstate;
        CData/*0:0*/ tb_ofdm_compare__DOT__dut__DOT__idle;
        CData/*0:0*/ tb_ofdm_compare__DOT__dut__DOT__go_tx;
        CData/*0:0*/ tb_ofdm_compare__DOT__dut__DOT__go_rx;
        CData/*0:0*/ tb_ofdm_compare__DOT__dut__DOT__map_valid;
        CData/*1:0*/ tb_ofdm_compare__DOT__dut__DOT__prbs_data;
        CData/*1:0*/ tb_ofdm_compare__DOT__dut__DOT__ref_rdata;
        CData/*0:0*/ tb_ofdm_compare__DOT__dut__DOT____Vcellinp__ref_bit_ram__a_we;
        CData/*0:0*/ tb_ofdm_compare__DOT__dut__DOT__fill_done;
        CData/*0:0*/ tb_ofdm_compare__DOT__dut__DOT__t_sv;
        CData/*0:0*/ tb_ofdm_compare__DOT__dut__DOT__r_sv;
        CData/*0:0*/ tb_ofdm_compare__DOT__dut__DOT__f_ssof;
        CData/*0:0*/ tb_ofdm_compare__DOT__dut__DOT__fft_sat;
        CData/*0:0*/ tb_ofdm_compare__DOT__dut__DOT__eq_we;
        CData/*0:0*/ tb_ofdm_compare__DOT__dut__DOT____Vcellinp__grid_ram__a_we;
        CData/*0:0*/ tb_ofdm_compare__DOT__dut__DOT__q_valid;
        CData/*0:0*/ tb_ofdm_compare__DOT__dut__DOT__q_eof;
        CData/*0:0*/ tb_ofdm_compare__DOT__dut__DOT__q_clip;
        CData/*0:0*/ tb_ofdm_compare__DOT__dut__DOT____VdfgTmp_h833f2c5f__0;
        CData/*0:0*/ tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__busy;
        CData/*0:0*/ tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__done;
        CData/*1:0*/ tb_ofdm_compare__DOT__dut__DOT__ref_bit_ram__DOT__a_rdata;
        CData/*1:0*/ tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__state;
        CData/*6:0*/ tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__m;
        CData/*4:0*/ tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__n;
        CData/*2:0*/ tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__state;
        CData/*6:0*/ tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__row;
        CData/*4:0*/ tb_ofdm_compare__DOT__dut__DOT__u_ofdm_tx__DOT__col;
        CData/*2:0*/ tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__state;
        CData/*6:0*/ tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__row;
        CData/*4:0*/ tb_ofdm_compare__DOT__dut__DOT__u_ofdm_rx__DOT__col;
        CData/*2:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__state;
        CData/*6:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cnt;
        CData/*3:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__stage;
        CData/*0:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__scaling;
        CData/*0:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__inv;
        CData/*0:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__half;
        CData/*0:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__rest;
        CData/*6:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__pos;
        CData/*6:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ia;
        CData/*6:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ib;
        CData/*5:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__k;
        CData/*0:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__last_word;
        CData/*0:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__last_bfly;
        CData/*6:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__widx;
        CData/*0:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT____Vlvbound_hc696a0b9__0;
        CData/*2:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__state;
        CData/*6:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__row;
        CData/*4:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__col;
        CData/*1:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__tp;
        CData/*0:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_en;
        CData/*3:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__v;
        CData/*1:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__cn;
        CData/*1:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__sn;
        CData/*1:0*/ tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__state;
        CData/*4:0*/ tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__n;
    };
    struct {
        CData/*7:0*/ tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__j;
        CData/*0:0*/ tb_ofdm_compare__DOT__dut__DOT__u_cp__DOT__last_j;
        CData/*0:0*/ tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__m_sof;
        CData/*1:0*/ tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__state;
        CData/*0:0*/ tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__pending;
        CData/*1:0*/ tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__got;
        CData/*1:0*/ tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__diff;
        CData/*1:0*/ tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__wrong;
        CData/*5:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__k;
        CData/*5:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__k;
        CData/*5:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__k;
        CData/*5:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__k;
        CData/*0:0*/ __VstlFirstIteration;
        CData/*0:0*/ __Vtrigprevexpr___TOP__tb_ofdm_compare__DOT__clk__0;
        CData/*0:0*/ __Vtrigprevexpr_hf812c94f__0;
        CData/*0:0*/ __Vtrigprevexpr_h46465c49__0;
        CData/*0:0*/ __VactDidInit;
        CData/*0:0*/ __VactContinue;
        SData/*12:0*/ tb_ofdm_compare__DOT__tx_addr;
        SData/*12:0*/ tb_ofdm_compare__DOT__rx_addr;
        SData/*15:0*/ tb_ofdm_compare__DOT__tx_len;
        SData/*11:0*/ tb_ofdm_compare__DOT__dut__DOT__map_index;
        SData/*11:0*/ tb_ofdm_compare__DOT__dut__DOT__eq_waddr;
        SData/*11:0*/ tb_ofdm_compare__DOT__dut__DOT____Vcellinp__grid_ram__a_addr;
        SData/*11:0*/ tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__idx;
        SData/*15:0*/ tb_ofdm_compare__DOT__dut__DOT__u_cpr__DOT__ptr;
        SData/*15:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__gi;
        SData/*15:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__gq;
        SData/*11:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__cf;
        SData/*11:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__sf;
        SData/*11:0*/ tb_ofdm_compare__DOT__dut__DOT__u_demap__DOT__idx;
        VlWide<64>/*2047:0*/ tb_ofdm_compare__DOT__txout_file;
        VlWide<64>/*2047:0*/ tb_ofdm_compare__DOT__rxfile;
        VlWide<64>/*2047:0*/ tb_ofdm_compare__DOT__tapfile;
        VlWide<64>/*2047:0*/ tb_ofdm_compare__DOT__vcdfile;
        IData/*31:0*/ tb_ofdm_compare__DOT__mode;
        IData/*31:0*/ tb_ofdm_compare__DOT__count;
        IData/*31:0*/ tb_ofdm_compare__DOT__offset;
        IData/*31:0*/ tb_ofdm_compare__DOT__i;
        IData/*31:0*/ tb_ofdm_compare__DOT__seed;
        IData/*31:0*/ tb_ofdm_compare__DOT__fd;
        IData/*31:0*/ tb_ofdm_compare__DOT__phase;
        IData/*31:0*/ tb_ofdm_compare__DOT__txr_rdata;
        IData/*31:0*/ tb_ofdm_compare__DOT__tx_cyc;
        IData/*31:0*/ tb_ofdm_compare__DOT__rx_cyc;
        IData/*31:0*/ tb_ofdm_compare__DOT__clip_tx;
        IData/*31:0*/ tb_ofdm_compare__DOT__clip_rx;
        VlWide<3>/*79:0*/ tb_ofdm_compare__DOT____Vcellinp__dut__csi_wdata;
        IData/*31:0*/ tb_ofdm_compare__DOT____Vcellinp__dut__rxw_wdata;
        VlWide<3>/*79:0*/ tb_ofdm_compare__DOT__dut__DOT__tap_rdata;
        IData/*31:0*/ tb_ofdm_compare__DOT__dut__DOT__rx_rdata;
        IData/*31:0*/ tb_ofdm_compare__DOT__dut__DOT__q_data;
        VlWide<3>/*79:0*/ tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__a_rdata;
        IData/*31:0*/ tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__s;
        IData/*31:0*/ tb_ofdm_compare__DOT__dut__DOT__u_prbs__DOT__s1;
        IData/*31:0*/ tb_ofdm_compare__DOT__dut__DOT__rx_ram__DOT__a_rdata;
        IData/*31:0*/ tb_ofdm_compare__DOT__dut__DOT__rx_ram__DOT____Vlvbound_hdfb64e05__0;
        IData/*31:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bitrev__Vstatic__i;
        IData/*17:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__cos_k;
        IData/*17:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__sin_k;
        IData/*23:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ar;
        IData/*23:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ai;
        IData/*23:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__br;
        IData/*23:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__bi;
    };
    struct {
        IData/*17:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__wr;
        IData/*17:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__wi;
        IData/*24:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__tr;
        IData/*24:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__ti;
        IData/*24:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__xr;
        IData/*24:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__xi;
        IData/*24:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__yr;
        IData/*24:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__yi;
        IData/*31:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_ph;
        IData/*23:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__yr;
        IData/*23:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__yi;
        IData/*23:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hr;
        IData/*23:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__hi;
        IData/*17:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_cos;
        IData/*17:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__nco_sin;
        IData/*31:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__ph_dopp;
        IData/*31:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__ph_del;
        IData/*31:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__ph;
        IData/*16:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__rc;
        IData/*16:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__rs;
        IData/*16:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__c0;
        IData/*16:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__c1;
        IData/*16:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__s0;
        IData/*16:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__s1;
        IData/*16:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__cb;
        IData/*16:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__sb;
        IData/*28:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__cp;
        IData/*28:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__sp;
        IData/*16:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__cv;
        IData/*16:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__u_nco__DOT__sv;
        IData/*20:0*/ tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q16__Vstatic__r;
        IData/*16:0*/ tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__i;
        IData/*16:0*/ tb_ofdm_compare__DOT__dut__DOT__u_quant__DOT__q;
        IData/*31:0*/ tb_ofdm_compare__DOT__dut__DOT__tx_ram__DOT__a_rdata;
        IData/*31:0*/ tb_ofdm_compare__DOT__dut__DOT__tx_ram__DOT____Vlvbound_hf6a64b4b__0;
        IData/*31:0*/ tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__bits;
        IData/*31:0*/ tb_ofdm_compare__DOT__dut__DOT__u_ber__DOT__errors;
        IData/*17:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__2__Vfuncout;
        IData/*17:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__3__Vfuncout;
        IData/*17:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__4__Vfuncout;
        IData/*17:0*/ __Vfunc_tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__qcos__5__Vfuncout;
        IData/*31:0*/ __VactIterCount;
        QData/*47:0*/ tb_ofdm_compare__DOT__dut__DOT__map_data;
        QData/*47:0*/ tb_ofdm_compare__DOT__dut__DOT__grid_a;
        QData/*47:0*/ tb_ofdm_compare__DOT__dut__DOT__grid_b;
        QData/*47:0*/ tb_ofdm_compare__DOT__dut__DOT__eq_wdata;
        QData/*47:0*/ tb_ofdm_compare__DOT__dut__DOT____Vcellinp__grid_ram__a_wdata;
        QData/*47:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__rs__Vstatic__q;
        QData/*41:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__p_rr;
        QData/*41:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__p_ii;
        QData/*41:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__p_ri;
        QData/*41:0*/ tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__p_ir;
        QData/*35:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__h_re_p;
        QData/*35:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__h_im_p;
        QData/*47:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__x_re_p;
        QData/*47:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__x_im_p;
        QData/*47:0*/ tb_ofdm_compare__DOT__dut__DOT__u_eq__DOT__sat24__Vstatic__s;
        VlUnpacked<IData/*31:0*/, 4640> tb_ofdm_compare__DOT__samples;
        VlUnpacked<VlWide<3>/*79:0*/, 4> tb_ofdm_compare__DOT__taps;
        VlUnpacked<VlWide<3>/*79:0*/, 4> tb_ofdm_compare__DOT__dut__DOT__tap_ram__DOT__mem;
        VlUnpacked<CData/*1:0*/, 4096> tb_ofdm_compare__DOT__dut__DOT__ref_bit_ram__DOT__mem;
        VlUnpacked<IData/*31:0*/, 4640> tb_ofdm_compare__DOT__dut__DOT__rx_ram__DOT__mem;
        VlUnpacked<QData/*47:0*/, 128> tb_ofdm_compare__DOT__dut__DOT__u_fft__DOT__mem;
        VlUnpacked<QData/*47:0*/, 4096> tb_ofdm_compare__DOT__dut__DOT__grid_ram__DOT__mem;
    };
    struct {
        VlUnpacked<IData/*31:0*/, 4608> tb_ofdm_compare__DOT__dut__DOT__tx_ram__DOT__mem;
        VlUnpacked<CData/*0:0*/, 4> __Vm_traceActivity;
    };
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_h02fe27b0__0;
    VlTriggerScheduler __VtrigSched_h7024fd61__0;
    VlTriggerScheduler __VtrigSched_ha1f19267__0;
    VlTriggerVec<1> __VstlTriggered;
    VlTriggerVec<5> __VactTriggered;
    VlTriggerVec<5> __VnbaTriggered;

    // INTERNAL VARIABLES
    Vtb_ofdm_compare__Syms* const vlSymsp;

    // CONSTRUCTORS
    Vtb_ofdm_compare___024root(Vtb_ofdm_compare__Syms* symsp, const char* v__name);
    ~Vtb_ofdm_compare___024root();
    VL_UNCOPYABLE(Vtb_ofdm_compare___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
