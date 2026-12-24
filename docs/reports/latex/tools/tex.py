"""English LaTeX parts: TikZ diagrams, survey tables, module table."""
import re, pathlib, scenes as sc
R=pathlib.Path(__file__).resolve().parents[4].as_posix()+'/'; L=R+'docs/reports/latex/'
SUB=[('thanh ghi header','header registers'),('16 xung training','16 training pulses'),('tối đa 4','at most 4'),('ngưỡng 3W','threshold 3W'),
 ('FSM 14 trạng thái','14-state FSM'),('Ghép gói (FSM ph)','Packet builder (FSM ph)'),('Kiểm tra gói','Packet check'),('Làm tròn gain','Round gain'),
 ('Làm tròn','Rounding'),('Chọn path','Select paths'),('Thanh ghi trễ','Delay register'),('bit lỗi','bit errors'),('bit đã phát','transmitted bits'),
 ('byte vào','bytes in'),('byte ra','bytes out'),('giải (','solve ('),('chu kỳ, clip','cycles, clip'),(' (bản UART; lb chỉ có khi SELFTEST = 1)',''),
 ('chia lõi FFT','shares the FFT core'),('dùng chung','shared'),('lệnh, frame ID,','commands, frame ID,'),('trạng thái','state'),('lỗi, chu kỳ','errors, cycles'),
 ('lệnh','command'),('mẫu RX','RX samples'),('mẫu TX','TX samples'),('trả lời','reply'),('trọng số w','weight w'),('tổng 64 bit','64-bit sums'),
 ('(nhân C hoặc Cᴴ)','(applies C or Cᴴ)'),('về 24 bit','to 24 bit'),('về Q2.14','to Q2.14'),('xung trước','previous pulse'),('làm tròn','rounding'),
 ('độ dài, CRC,','length, CRC,'),('CSI từ PC','CSI from PC'),('rbuf 1024 byte','rbuf 1024 bytes')]
def en(t):
    for a,b in SUB: t=t.replace(a,b)
    return t
MAP=[('Cᴴ','$C^H$'),('pᴴq','$p^Hq$'),('|r|²','$|r|^2$'),('|y|²','$|y|^2$'),('z(k−1)','$z_{k-1}$'),('→','$\\to$'),('←','$\\leftarrow$'),('Σ','$\\Sigma$'),('α','$\\alpha$'),('β','$\\beta$'),('λ','$\\lambda$'),('×','$\\times$'),('±','$\\pm$'),('−','$-$'),('·','$\\cdot$'),('≤','$\\le$'),('µ','$\\mu$')]
def esc(t):
    for c in '&%#_': t=t.replace(c,'\\'+c)
    for a,b in MAP: t=t.replace(a,b)
    return re.sub(r'(?<![$\\])([<>])(?!\$)',r'$\1$',t)
VN=re.compile('[àáảãạăằắẳẵặâầấẩẫậèéẻẽẹêềếểễệìíỉĩịòóỏõọôồốổỗộơờớởỡợùúủũụưừứửữựỳýỷỹỵđÀÁẢÃẠĂẰẮẲẴẶÂẦẤẨẪẬÈÉẺẼẸÊỀẾỂỄỆÌÍỈĨỊÒÓỎÕỌÔỒỐỔỖỘƠỜỚỞỠỢÙÚỦŨỤƯỪỨỬỮỰỲÝỶỸỴĐ]')
def tikz(s,name,width=24.4,height=14.2):
    x0,y0,x1,y1=s.extent(); k=min(width/(x1-x0),height/(y1-y0))
    P=lambda x,y:f'({k*(x-x0):.2f},{-k*(y-y0):.2f})'
    o=['% RTL block diagram of '+s.name.replace('_','\\_')+', same content as docs/diagrams/otfs_rtl_full.drawio','\\begin{tikzpicture}[rtl]']
    for key,(x,y,w,h,t,sub,kind) in sorted(s.B.items(),key=lambda q:(q[1][6]!='frame',-q[1][2])):
        t,sub=en(t),en(sub)
        if kind=='frame':
            o.append(f'\\draw[khung] {P(x,y)} rectangle {P(x+w,y+h)};\n\\node[tenkhung] at {P(x,y)} {{{esc(t)}}};'); continue
        body=esc(t) if kind=='port' else '\\textbf{'+esc(t)+'}'+''.join('\\\\[-1pt]{\\phu '+esc(q)+'}' for q in sub.split('\n') if q)
        o.append(f'\\node[{kind}, minimum width={k*w:.2f}cm, minimum height={k*h:.2f}cm] at {P(x+w/2,y+h/2)} {{{body}}};')
    for e in s.E: o.append('\\draw[day] '+' -- '.join(P(*q) for q in s.path(e)[2])+';')
    for e in s.E:
        if e[2]: o.append(f'\\node[nhan] at {P(*s.mid(s.path(e)[2],e[5]))} {{{esc(en(e[2]))}}};')
    txt='\n'.join(o)+'\n\\end{tikzpicture}\n'; assert not VN.search(txt),VN.search(txt).group()
    open(L+f'figures/{name}.tex','w',encoding='utf-8').write(txt)
for s,n in zip(sc.SCENES,('top','otfs_core','packet_endpoint','cg_solver','estimator')):
    if n not in ('top','packet_endpoint','otfs_core','estimator','cg_solver'): tikz(s,n)  # hand-edited: plain labels, do not regenerate

# ---- survey: names and links come from the Vietnamese survey file, the text is written in English here
md=open(R+'docs/reports/BAO_CAO_SURVEY_CHON_DE_TAI_OTFS.md',encoding='utf-8').read()
EN={
'B01':("Zynq RFSoC OTFS transmitter and receiver, VHDL checked against MATLAB. Reports resources, clock, power and a design latency of 12.17 \\textmu s.","Has block diagrams, stream sizes and a resource table that serve as a model for this report.","Hardware and measurement scope differ from the Cyclone IV E. The authors leave RF integration for later."),
'B02':("OTFS transceiver on Artix-7 with a radix-2 R2MDC FFT. Compares a complex multiplier with CORDIC in LUT/FF, frequency, latency and power.","Gives an architecture comparison for when resources must be cut or timing improved.","The public abstract shows some percentages incorrectly. Numbers must be re-measured in LE, RAM and DSP on the DE2-115."),
'B03':("USRP/LabVIEW testbed with synchronization, CFO and DC offset. Measures BER and FER against transmit gain for 4-QAM and 16-QAM, averaged over 10,000 frames per gain.","Shows how to split work between radio and host, how to record denominators and how to compare OTFS and OFDM on one device.","RF impairments and transmit gain are not equivalent to digital noise and UART errors."),
'B04':("USRP and GPU doing transmission, reception, channel estimation and message passing (MP). Compares throughput normalized by Doppler at equal modulation, code rate and SNR.","Shows how to control test conditions and account for pilot and CP overhead.","The RF/GPU setup and a 23-tap TDL channel differ from the present board and its small set of few-tap cases."),
'B05':("Delay--Doppler waveform with an equalizer. Simulated BLER against OFDM for high-Doppler, short-packet and multi-antenna cases.","Explains why OTFS suits time-varying channels.","Results depend on the equalizer and simulation setup. No RTL budget and no host--board path."),
'B06':("Merges the OTFS transforms with OFDM modulation and demodulation. Compares the number of complex multiplications of the two paths.","Basis of our reduced path with FFT/IFFT along Doppler and of the full-versus-reduced test.","Operation counts are analytical. Scaling, word length and timing still have to be checked on the present design."),
'B07':("Analyses interference and uses message passing (MP) for symbol detection. Considers BER, convergence, operations and memory.","Suggests measuring accuracy, iteration count and detector cost together.","MP has a different structure from our LMMSE-CG. MP iteration counts do not carry over to CG."),
'B08':("Embedded pilot and guard region, threshold-based estimation and MP. Compares BER with ideal CSI and computes overhead against Doppler.","A pattern for a test comparing true CSI with estimated CSI.","An embedded pilot differs from our separate 4,096-sample training, so its overhead ratio cannot be reused."),
'B09':("Rake/MRC with decision feedback for zero-padded OTFS. Considers BER, complexity and convergence speed.","A reference for the benefit and cost of iterative equalization.","Exploits the zero-padding structure. Using it with a CP per sub-symbol requires re-validating the model."),
'B10':("DI-S-MMSE turbo equalizer that exploits sparsity. Considers BER and complexity; simulation reports a 0.2 dB loss from sparsification at BER $10^{-4}$.","Reproducible code and a way to compare BER against complexity.","Turbo, GMRES and FSPAI differ from our CG. The BER figures only represent the paper's configuration."),
'GIT01':("MATLAB/Python with a delay--Doppler grid, modulation, Doppler channel, pilot and MP. Has tests for pulse type, NMSE and SER.","Has both per-block examples and complete scenarios.","Check the DD axes, CP, serialization order and scaling before using it as a vector source."),
'GIT02':("GUI and waveform profiles. Records BER, SER, FER, throughput and detector iteration count per case.","A model for run configuration and result plots that include the frame count.","Depends on MATLAB and toolboxes. Simulated metrics do not include a board or UART path."),
'GIT03':("MATLAB scripts reproducing LMMSE, DI-S-MMSE and turbo equalization, with a configurable iteration count.","Easy to trace from a script to the BER measurement of Li \\& Yu 2023.","Shares its evidence with that paper, and its algorithm differs from the fixed-point solver used here."),
'GIT04':("Embedded-pilot estimation, DD response plots, NMSE against pilot SNR and BER against data SNR.","Clear examples for showing fractional Doppler.","The estimator uses an embedded pilot, so vectors for the training sequence of this project must be generated by us."),
'GIT05':("Python from data generation and modulation to training and evaluating an estimator. The README has channel and pilot figures.","Useful for organizing the flow and illustrating the channel.","The README gives no quantitative thresholds. Training a model is beyond the estimator of this project's scope."),
'GIT06':("MATLAB simulation of TX/RX, multipath, MP and BER, used as the environment for adaptive modulation.","Has an example of measuring BER in a changing channel.","The underwater adaptive-modulation context differs from the laboratory scenario of this project."),
'GIT07':("GNU Radio flowgraph with a file-transfer demo, according to the README.","Its TX/RX block layout is easy to reuse when explaining a demo.","The README publishes no BER or latency benchmark. Our demo prefers PRBS so every bit can be verified."),
'GIT08':("Receiver with dense LMMSE, PCG and paired Monte Carlo simulation.","Suggests how to fix the inputs and compare solver solutions.","Its reduced prefix differs from a CP per sub-symbol. A measurement reference only; it does not replace our golden model."),
'GIT09':("UART in Verilog with valid/ready, stop-bit and overrun errors, and a cocotb testbench.","Useful for designing UART tests, stalls and corrupted bytes.","The repository is no longer maintained. CRC, COBS and frame control must still be checked against the protocol of this project."),
'GIT10':("COBS and COBS-R in C, with C and Python tests and a description of overhead and the 0x00 delimiter.","Provides original and encoded byte examples for comparing Python with RTL.","Plain COBS must be used exactly as specified. CRC and frame state are checked at our protocol layer."),
'TM01':("Cyclone IV E EP4CE115, 114,480 LE, about 3.9 Mbit RAM and 266 multipliers per the vendor. Has a USB-Blaster and a DB9 RS-232 port.","The board we already have. Separates the programming cable from the I/Q cable, which suits presenting one frame at a time.","UART at 115200 8N1 limits the demo speed. The large configuration needs a confirmed fit, timing and a real run."),
'TM02':("Artix-7, USB-JTAG/UART, DDR3L, Ethernet.","A reference kit for FPGA demos and the Xilinx tool flow.","Changing board means Vivado, new pins, constraints, IP and repeating all verification."),
'TM03':("RFSoC with integrated high-speed ADC/DAC, Arm CPU and programmable logic.","The platform closest to Isik et al. 2023, and supports research from FPGA to RF.","Needs its own kit and RFSoC development flow. The resource gap makes numbers hard to compare with the DE2-115."),
'TM04':("Two-channel SDR, 70 MHz--6 GHz, USB 3.0 and up to 56 MHz instantaneous RF bandwidth per the vendor.","Convenient for extending to an RF demo with a host PC.","Needs an SDR, UHD and sample-stream processing. A modem and RF tests would have to be added."),
'TM05':("Kintex-7, two RF daughterboard slots, PCIe/10 GigE, up to 160 MHz baseband depending on configuration.","A wideband testbed platform; its split between radio and host can be studied (see Yap et al. 2023).","Frequency range and bandwidth depend on the daughterboard. Integration needs suitable networking and synchronization."),
'TM06':("Zynq RFSoC, four TX/RX channels, up to 400 MHz bandwidth per the vendor.","Resources and RF suited to wideband, multi-channel research.","More complex than the baseband single-antenna requirement. Device bandwidth does not set the goodput of an OTFS modem."),
'TM07':("Educational SDR with one TX and one RX, 325 MHz--3.8 GHz, up to 20 MHz instantaneous bandwidth, USB 2.0, libiio.","Fits a SISO RF demo direction and has a GNU Radio/Python ecosystem.","USB 2.0 throughput and RF bandwidth are separate figures. Using it needs extra integration and RF path measurements."),
'TM08':("RF channel emulator with multi-port configurations for fading, mesh and MIMO.","A reference for building controlled and repeatable channel cases.","Needs specialized lab equipment. The number of paths depends on bandwidth and configuration."),
'TM09':("Vector signal generator, modulation bandwidth up to 2 GHz, optional fading simulation up to 800 MHz per the vendor.","A reference for testing receivers with standard signals and known fading cases.","Capabilities depend on options, and measuring errors still needs a receiver and its own measurement."),
'TM10':("Commercial toolbox for link simulation. The OTFS example shows a channel with Doppler, estimation and equalization compared with OFDM.","Easy to view diagrams, compare results and make illustrations.","Needs a license and a suitable version. Floating-point results must be compared with the RTL's fixed-point conventions."),
}
EN.update({
'B01':("OTFS transmitter and receiver on a Zynq RFSoC board, with the hardware code checked against a MATLAB model. Reports resource use, clock speed, power and a delay of 12.17 \\textmu s.","Has block diagrams, data sizes and a resource table that serve as a model for this report.","Hardware and measurement scope differ from the Cyclone IV E. The authors leave radio integration for later."),
'B02':("OTFS transceiver on an Artix-7 FPGA. Compares two ways to build the complex multiplier (a multiplier circuit or CORDIC) in resource use, speed, delay and power.","Gives an architecture comparison for when resources must be cut or speed improved.","The public abstract shows some percentages incorrectly. The numbers must be measured again on the DE2-115."),
'B06':("Shows that the OTFS transforms can be merged into the OFDM steps, and counts the multiplications this saves.","Basis of the shortened transform chain of this project and of the test that compares the full and shortened versions.","The savings are counted on paper. Number sizes and timing still have to be checked on the present design."),
'B08':("Estimates the channel from a pilot symbol placed inside the data grid. Compares the error rate with perfect channel knowledge and computes the extra data sent (overhead) against Doppler.","A pattern for a test that compares perfect channel knowledge with an estimate.","A pilot inside the data differs from the separate 4,096-sample training signal used here, so its overhead figures cannot be reused."),
'GIT01':("MATLAB and Python code for OTFS: the delay--Doppler grid, modulation, a channel with Doppler, pilots and a detector. Has tests of pulse shape and of estimation and symbol errors.","Has both per-block examples and complete scenarios.","The axes, prefix, order of samples and scaling must be checked before using it as a source of test data."),
'GIT08':("A receiver that corrects the channel with a full-matrix method and with an iterative method, tested with many paired random runs.","Suggests how to keep the inputs fixed and compare the answers of the two methods.","Its shortened prefix differs from the prefix per column used here. A measurement reference only; it does not replace the reference model of this project."),
'GIT09':("Serial-port (UART) hardware code with detection of framing and overrun errors, and a test setup.","Useful for designing serial-port tests, including pauses and corrupted bytes.","The repository is no longer maintained. The error check, packet framing and frame control must still be verified against the protocol of this project."),
'TM01':("Cyclone IV E EP4CE115 chip with 114,480 logic elements, about 3.9 Mbit of memory and 266 multipliers according to the vendor. Has a programming port (USB-Blaster) and a serial port (DB9 RS-232).","The board already available to the group. It separates the programming cable from the sample cable, which suits the presentation of one frame at a time.","The serial port at 115200 baud limits the demo speed. The large configuration needs a confirmed fit, timing and a real run."),
'TM03':("A chip that combines fast radio converters, a processor and programmable logic.","The platform closest to Isik et al. 2023, and supports research from FPGA to radio.","Requires its own kit and development tools. The difference in size makes the figures hard to compare with the DE2-115."),
'TM04':("Software-defined radio with two channels covering 70 MHz to 6 GHz, connected by USB 3.0, with up to 56 MHz of radio bandwidth according to the vendor.","Suitable for extension to a radio demonstration with a host PC.","Requires the radio, its driver software and handling of the sample stream. A modem and radio tests would have to be added."),
})
def head(c):
    links=[]
    def keep(m): links.append((m[1],m[2])); return f'@@{len(links)-1}@@'
    t=re.sub(r'\[([^\]]+)\]\(([^)]+)\)',keep,c.strip())
    for a,b in (('và cộng sự','et al.'),(', bản tác giả 2017',', 2017 (author version)'),(' · ',' $\\cdot$ ')): t=t.replace(a,b)
    t=esc(t).replace('\\$\\cdot\\$','$\\cdot$')
    for i,(a,u) in enumerate(links):
        nm=esc(a).replace('/','/\\allowbreak{}').replace('\\_','\\_\\allowbreak{}')
        t=t.replace(f'@@{i}@@','\\href{'+u.replace('%','\\%').replace('#','\\#').replace('_','\\_').replace('&','\\&')+'}{'+nm+'}')
    return t.replace('Ví dụ OTFS','OTFS example').replace('Manual','Manual')
out=['% Generated by the report tooling from the survey of docs/reports/BAO_CAO_SURVEY_CHON_DE_TAI_OTFS.md; 10 sources chosen for relevance.']
PICK=(('Papers',('B01','B02','B06','B08')),('GitHub repositories',('GIT01','GIT08','GIT09')),('Commercial products',('TM01','TM03','TM04')))
allrows={m[1]:head(m[2]) for l in md.split('\n') if (m:=re.match(r'\| ((?:B|GIT|TM)\d\d) \| (.*?) \|',l))}
hdr='\\textbf{Source} & \\textbf{Function and reported figures} & \\textbf{Strengths} & \\textbf{Limits for this project}'
out.append('\\begingroup\\footnotesize\n\\begin{longtable}{@{}L{3.2cm}L{4.4cm}L{3.2cm}L{3.8cm}@{}}\n\\caption{Survey of 10 sources: papers, GitHub repositories and commercial products}\\label{tab:survey}\\\\\n\\toprule %s \\\\ \\midrule \\endfirsthead\n\\toprule %s \\\\ \\midrule \\endhead\n\\bottomrule \\endfoot'%(hdr,hdr))
n_all=sum(len(ids) for _,ids in PICK); k=0
for title,ids in PICK:
    out.append('\\multicolumn{4}{@{}l}{\\textbf{%s}}\\\\\\addlinespace'%title)
    for i in ids:
        k+=1; a_,b_,c_=EN[i]; out.append(f'{allrows[i]} & {a_} & {b_} & {c_} \\\\'+(' \\addlinespace' if k<n_all else ''))
out.append('\\end{longtable}\\endgroup\n')
assert n_all==10
txt='\n'.join(out); assert not VN.search(txt),VN.search(txt).group()
# survey.tex is now edited by hand (numbered citations), so it is not written here

# ---- module table
G=[('Board and serial link',[
 ('de2_115_top','Connects all blocks to the pins of the board and drives the status indicators','Settings for grid size, self-test build and training','tb_top_g0, tb_top_g4'),
 ('reset_sync','Asserts reset immediately and releases it synchronously with the clock','Two flip-flops (1-bit memory cells)','tb_reset_sync'),
 ('uart_rx','Receives serial bytes; short glitches on the start bit are rejected','Input filter, bit-timing counter, shift register','tb_uart_rx'),
 ('uart_tx','Transmits serial bytes back to back without gaps','Bit-timing counter, 10-bit shift register','tb_uart_tx'),
 ('byte_fifo','First-in first-out buffer of 1,024 bytes','Block memory, output register, wrapping pointers','tb_byte_fifo'),
 ('cobs_dec, cobs_enc','Remove and apply COBS framing, so that a zero byte marks only the end of a packet','Counter for each block, buffer when encoding','tb_cobs'),
 ('crc32','Cyclic redundancy check (CRC-32), one byte per clock cycle','32-bit register and a small XOR network','tb_crc32'),
 ('packet_endpoint','Validates incoming packets and constructs outgoing ones','1,024-byte memory, error checks, 3-phase controller','tb_packet_endpoint'),
 ('frame_ctrl','Executes the commands of the PC and tracks the frame state','State machine driven by requests; settings checked before running','tb_frame_ctrl, tb_frame_ctrl_g0, tb_frame_ctrl_g5'),
 ('loopback_selftest','Executes 4,000 frames without a PC','Copies the transmit memory to the receive memory and accumulates errors','tb_loopback_selftest, tb_top_selftest')]),
('Transmission and shared blocks',[
 ('otfs_core','Integrates all transmit and receive blocks and sequences their operation','State machines: 6 states for transmission, 8 for reception','tb_otfs_core, tb_vectors_cg'),
 ('prbs32','Generates pseudo-random bits from a seed','32-bit shift register with feedback','tb_prbs32'),
 ('qpsk_mapper','Maps two bits to one QPSK symbol','Derives the signs of I and Q from the bits','tb_qpsk_mapper'),
 ('otfs_tx','Passes each grid row through the FFT and writes the result back','Controller and row address counter','tb_otfs_tx'),
 ('fft_row_core','FFT or inverse FFT of 4 to 32 points that preserves signal energy','One butterfly reused in every stage; five-state controller','tb_fft_row_core'),
 ('fft_arbiter','Allows transmission and reception to share the FFT core','Multiplexer between two users','tb_otfs_core'),
 ('frame_ram','Two-port memory for the grid, samples, bits and paths','FPGA block memory; a read takes 1 clock cycle','tb_frame_ram'),
 ('cp_insert','Reads the grid by column and inserts the prefix','Controller and address calculation','tb_cp_insert'),
 ('iq_quant','Reduces a 24-bit sample to 16 bits','Rounds, saturates and reports clipping','tb_iq_quant'),
 ('training_gen','Generates the 4,096 training samples','Counter; 16 pulses, 256 samples apart','tb_training_gen')]),
('Reception, channel compensation and channel estimation',[
 ('cp_remove','Removes the prefix and reconstructs the grid','Row and column counters','tb_cp_remove'),
 ('otfs_rx','FFT of each grid row','Reuses otfs_tx set to the forward direction','tb_otfs_tx'),
 ('qpsk_demapper','Converts the signs of I and Q back to two bits','Reads the memory and extracts the sign bits','tb_qpsk_demapper'),
 ('ber_counter','Compares with the transmitted bits and counts errors','XOR gates and a 32-bit adder','tb_ber_counter'),
 ('perf_counters','Counts clock cycles of transmission and reception, and clipping events','Four 32-bit counters','tb_otfs_core'),
 ('frame_sync','Determines the frame start (offset of 0 to 16 samples)','Energy sums compared with a threshold','tb_frame_sync'),
 ('channel_estimator','Estimates delay, Doppler shift and gain of up to four paths','8-state controller; one multiply-accumulate unit reused','tb_channel_estimator'),
 ('vec_angle','Angle and length of a complex number','CORDIC with 24 steps','tb_vec_angle'),
 ('cg_solver','Compensates the channel by the conjugate gradient method','14-state controller, 4 vector memories','tb_cg_solver'),
 ('chan_apply','Applies the channel or its adjoint from the list of paths','Pipeline, one path per clock cycle','tb_chan_apply'),
 ('phase_nco','cos and sin of the Doppler phase','32-bit phase generator','tb_phase_nco'),
 ('complex_mac','Multiply-accumulate of complex numbers','Four $24\\times24$ multipliers, 64-bit sums','tb_complex_mac'),
 ('vec_alu','Computes $a\\pm kb$ for entire vectors','Two multipliers, rounding, clipping','tb_vec_alu'),
 ('fixed_div','Computes the step sizes $\\alpha$ and $\\beta$ by division','Serial divider, one bit per clock cycle','tb_fixed_div')])]
o=['\\begingroup\\scriptsize','\\begin{longtable}{@{}L{3.5cm}L{3.8cm}L{3.7cm}L{3.4cm}@{}}\\caption{RTL modules and their tests}\\label{tab:modules}\\\\\\toprule',
 '\\textbf{Module}&\\textbf{Function}&\\textbf{Main structure}&\\textbf{Test (testbench)}\\\\\\midrule\\endfirsthead\\toprule\\textbf{Module}&\\textbf{Function}&\\textbf{Main structure}&\\textbf{Test (testbench)}\\\\\\midrule\\endhead\\bottomrule\\endfoot']
for h,rs in G:
    o.append('\\multicolumn{4}{@{}l}{\\textbf{%s}}\\\\\\addlinespace'%h)
    for m,f,c,tt in rs:
        cd=lambda s:', '.join('\\code{%s}'%x.strip() for x in s.split(','))
        o.append(' & '.join([cd(m),f if '$' in f else f.replace('_','\\_'),c if '$' in c else c.replace('_','\\_'),cd(tt)])+' \\\\')
    o.append('\\addlinespace')
o.pop(); o+=['\\end{longtable}\\endgroup']
open(L+'modules.tex','w',encoding='utf-8').write('\n'.join(o)+'\n')
print('ok',sum(len(r) for _,r in G),'modules')
