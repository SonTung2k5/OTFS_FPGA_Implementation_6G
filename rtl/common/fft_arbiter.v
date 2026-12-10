// Shares fft_row_core between otfs_tx (client 0) and otfs_rx (client 1). Pure mux (spec 8.5).
// Change sel only while the FFT is idle. The unselected client sees ready = 0 and valid = 0.
module fft_arbiter (
    input         sel,
    // client 0: m_* goes to the FFT, s_* comes back
    input         c0_inverse,
    input         c0_m_valid,
    output        c0_m_ready,
    input  [47:0] c0_m_data,
    input         c0_m_sof,
    input         c0_m_eof,
    output        c0_s_valid,
    input         c0_s_ready,
    output [47:0] c0_s_data,
    // client 1
    input         c1_inverse,
    input         c1_m_valid,
    output        c1_m_ready,
    input  [47:0] c1_m_data,
    input         c1_m_sof,
    input         c1_m_eof,
    output        c1_s_valid,
    input         c1_s_ready,
    output [47:0] c1_s_data,
    // FFT core
    output        f_inverse,
    output        f_s_valid,
    input         f_s_ready,
    output [47:0] f_s_data,
    output        f_s_sof,
    output        f_s_eof,
    input         f_m_valid,
    output        f_m_ready,
    input  [47:0] f_m_data
);
    assign f_inverse  = sel ? c1_inverse : c0_inverse;
    assign f_s_valid  = sel ? c1_m_valid : c0_m_valid;
    assign f_s_data   = sel ? c1_m_data  : c0_m_data;
    assign f_s_sof    = sel ? c1_m_sof   : c0_m_sof;
    assign f_s_eof    = sel ? c1_m_eof   : c0_m_eof;
    assign f_m_ready  = sel ? c1_s_ready : c0_s_ready;

    assign c0_m_ready = !sel && f_s_ready;
    assign c1_m_ready =  sel && f_s_ready;
    assign c0_s_valid = !sel && f_m_valid;
    assign c1_s_valid =  sel && f_m_valid;
    assign c0_s_data  = f_m_data;
    assign c1_s_data  = f_m_data;
endmodule
