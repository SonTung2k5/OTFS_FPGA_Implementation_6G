"""RTL block diagrams drawn once (units: inches), written to draw.io and to PowerPoint."""
import html, math
from xml.sax.saxutils import quoteattr
COL={'sub':('DAE8FC','6C8EBF'),'dp':('D5E8D4','82B366'),'reg':('FFF2CC','D6B656'),'sync':('F8CECC','B85450'),
     'comb':('FFFFFF','666666'),'port':('E1D5E7','9673A6'),'ext':('F5F5F5','666666'),'frame':(None,'333333')}
class Scene:
    def __init__(s,name,module): s.name,s.module,s.B,s.E,s.T=name,module,{},[],[]
    def box(s,k,x,y,w,h,t,sub='',kind='dp'): s.B[k]=(x,y,w,h,t,sub,kind)
    def edge(s,a,b,label='',via=(),real=None,lp=None):
        """a, b: 'box.side' or 'box.side.fraction'; via: corner points; real: instance pairs it stands for."""
        s.E.append((a,b,label,list(via),real,lp))
    def text(s,x,y,w,h,t): s.T.append((x,y,w,h,t))
    def anchor(s,a):
        k,side,*f=a.split('.',2); f=float(f[0]) if f else .5
        x,y,w,h=s.B[k][:4]
        return k,{'l':(0,f),'r':(1,f),'t':(f,0),'b':(f,1)}[side],(x+w*{'l':0,'r':1}.get(side,f),y+h*{'t':0,'b':1}.get(side,f))
    def path(s,e):
        a,b=s.anchor(e[0]),s.anchor(e[1]); p=[a[2],*e[3],b[2]]
        if not e[3] and abs(p[0][0]-p[1][0])>1e-3 and abs(p[0][1]-p[1][1])>1e-3: raise ValueError(('slanted',s.name,e[:2],p))
        for q,r in zip(p,p[1:]):
            if abs(q[0]-r[0])>1e-3 and abs(q[1]-r[1])>1e-3: raise ValueError(('slanted',s.name,e[:2],p))
        return a,b,p
    def mid(s,p,lp):
        if lp: return lp
        seg=max(zip(p,p[1:]),key=lambda q:abs(q[0][0]-q[1][0])+abs(q[0][1]-q[1][1]))
        return ((seg[0][0]+seg[1][0])/2,(seg[0][1]+seg[1][1])/2)
    def extent(s):
        xs=[v[0] for v in s.B.values()]; ys=[v[1] for v in s.B.values()]
        xe=[v[0]+v[2] for v in s.B.values()]; ye=[v[1]+v[3] for v in s.B.values()]
        for t in s.T: xs.append(t[0]); xe.append(t[0]+t[2]); ys.append(t[1]); ye.append(t[1]+t[3])
        for e in s.E:
            for x,y in s.path(e)[2]: xs.append(x);xe.append(x);ys.append(y);ye.append(y)
        return min(xs),min(ys),max(xe),max(ye)

U=dict  # nothing else: keeps the scene code below flat
# ---------------------------------------------------------------- 1. board top
T=Scene('de2_115_top','de2_115_top')
T.box('F',1.2,0,11.3,5.3,'de2_115_top (bản UART; lb chỉ có khi SELFTEST = 1)',kind='frame')
T.box('urx',1.45,.55,1.5,.9,'urx','uart_rx'); T.box('rxfifo',3.4,.55,1.5,.9,'rxfifo','byte_fifo 1024',kind='reg')
T.box('utx',1.45,2.2,1.5,.9,'utx','uart_tx'); T.box('txfifo',3.4,2.2,1.5,.9,'txfifo','byte_fifo 1024',kind='reg')
T.box('pe',5.35,.55,1.65,2.55,'pe','packet_endpoint\nCOBS, CRC32',kind='sub')
T.box('fc',7.9,.55,1.6,2.55,'fc','frame_ctrl\nlệnh, frame ID,\ntrạng thái')
T.box('u_core',10.6,.55,1.65,2.55,'u_core','otfs_core\nTX + RX OTFS',kind='sub')
T.box('urst',1.45,3.8,1.5,.8,'urst','reset_sync',kind='sync')
T.box('lb',7.9,3.8,1.6,.8,'lb','loopback_selftest')
T.box('led',10.6,3.8,1.65,.8,'Logic LED','LEDG, LEDR',kind='comb')
for k,y in (('UART_RXD',1.0),('UART_TXD',2.65),('KEY[0]',4.2),('KEY[1]',4.95)): T.box(k,0,y-.17,.95,.34,k,kind='port')
T.edge('UART_RXD.r','urx.l',real=[('IN','urx')]); T.edge('utx.l','UART_TXD.r',real=[('utx','OUT')]); T.edge('KEY[0].r','urst.l',real=[('IN','urst')])
T.edge('KEY[1].r','lb.l','',[(7.6,4.95),(7.6,4.2)],real=[])
T.edge('urx.r','rxfifo.l','8'); T.edge('rxfifo.r','pe.l.%.6f'%(.45/2.55),'8')
T.edge('pe.l.%.6f'%(2.1/2.55),'txfifo.r','8'); T.edge('txfifo.l','utx.r','8')
for i,(a,b,l) in enumerate((('pe','fc','lệnh'),('pe','fc','payload 8'),('fc','pe','trả lời'))):
    f='.%.6f'%((.45+.8*i)/2.55); T.edge(a+('.r' if a=='pe' else '.l')+f,b+('.l' if b=='fc' else '.r')+f,l)
for i,(a,b,l) in enumerate((('fc','u_core','start, mode'),('fc','u_core','mẫu RX 32'),('fc','u_core','CSI 80'),('u_core','fc','mẫu TX 32'),('u_core','fc','lỗi, chu kỳ'))):
    f='.%.6f'%((.35+.46*i)/2.55); T.edge(a+('.r' if a=='fc' else '.l')+f,b+('.l' if b=='u_core' else '.r')+f,l)
T.edge('lb.t','u_core.b.0.25','',[(8.7,3.45),(10.6+1.65*.25,3.45)]); T.edge('u_core.b.0.7','led.t.0.7',real=[('u_core','OUT')])
# ---------------------------------------------------------------- 2. otfs_core
C=Scene('otfs_core','otfs_core')
C.box('F',-.05,0,13.0,5.75,'otfs_core',kind='frame')
W,H=1.5,.64
def c(k,x,y,sub,kind='dp',h=H): C.box(k,x,y,W,h,k,sub,kind)
c('u_prbs',.4,.35,'prbs32'); c('u_map',2.45,.35,'qpsk_mapper'); c('grid_ram',4.55,.35,'frame_ram\nM×N × 48 bit\ndùng chung','reg',3.2)
c('u_cp',7.1,.35,'cp_insert'); c('u_quant',9.1,.35,'iq_quant'); c('tx_ram',11.15,.35,'frame_ram × 32','reg'); c('u_train',9.1,1.2,'training_gen')
c('u_otfs_tx',7.1,2.0,'otfs_tx (IFFT)','sub'); c('u_otfs_rx',7.1,2.85,'otfs_rx (u_rows)','sub')
c('u_arb',9.1,2.0,'fft_arbiter\nchia lõi FFT','comb',1.49); c('u_fft',11.15,2.0,'fft_row_core\nFFT/IFFT\ndùng chung','dp',1.49)
c('u_demap',7.1,3.95,'qpsk_demapper'); c('u_ber',9.1,3.95,'ber_counter'); c('u_perf',11.15,3.95,'perf_counters'); c('ref_bit_ram',9.1,4.85,'frame_ram × 2','reg')
c('rx_ram',.4,2.0,'frame_ram × 32','reg'); c('u_cpr',2.45,2.0,'cp_remove'); c('u_sync',.4,3.15,'frame_sync'); c('u_est',2.45,3.15,'channel_estimator','sub')
c('tap_ram',2.45,4.2,'frame_ram 4 × 80','reg'); c('u_cg',4.55,4.2,'cg_solver\nLMMSE','sub',.9)
for k,x,y in (('tx_seed',-1.15,.67),('mẫu RX',-1.15,2.32),('CSI từ PC',-1.15,4.52),('mẫu TX',13.15,.67),('chu kỳ, clip',13.15,4.27),('bit lỗi',13.15,4.9)): C.box(k,x,y-.16,1.0,.32,k,kind='port')
C.edge('tx_seed.r','u_prbs.l',real=[('IN','u_prbs')]); C.edge('mẫu RX.r','rx_ram.l',real=[('IN','rx_ram')]); C.edge('CSI từ PC.r','tap_ram.l',real=[('IN','tap_ram')])
C.edge('tx_ram.r','mẫu TX.l',real=[('tx_ram','OUT')]); C.edge('u_perf.r','chu kỳ, clip.l',real=[('u_perf','OUT')])
C.edge('u_ber.r.0.8','bit lỗi.l','',[(10.85,3.95+.8*H),(10.85,4.9)],real=[('u_ber','OUT')])
C.edge('u_prbs.r','u_map.l','2'); C.edge('u_map.r','grid_ram.l.0.1','48')
C.edge('u_prbs.b','ref_bit_ram.l','bit đã phát',[(1.15,1.45),(.12,1.45),(.12,5.5),(8.8,5.5),(8.8,4.85+H/2)],lp=(6.9,5.5))
gy=lambda y:'.%.6f'%((y-.35)/3.2)
C.edge('grid_ram.r.0.1','u_cp.l','48'); C.edge('u_cp.r','u_quant.l','48'); C.edge('u_quant.r','tx_ram.l','32'); C.edge('u_train.r','tx_ram.b','',[(11.9,1.2+H/2)])
for k,y in (('u_otfs_tx',2.0),('u_otfs_rx',2.85)):
    for f,fwd in ((.25,1),(.75,0)):
        yy=y+H*f; a,b='grid_ram.r'+gy(yy),f'{k}.l.{f}'; C.edge(*((a,b) if fwd else (b,a)),'')
        a,b=f'{k}.r.{f}','u_arb.l.%.6f'%((yy-2)/1.49); C.edge(*((a,b) if fwd else (b,a)),'')
for f,fwd in ((.3,1),(.7,0)): C.edge(*((f'u_arb.r.{f}',f'u_fft.l.{f}') if fwd else (f'u_fft.l.{f}',f'u_arb.r.{f}')),'48')
C.edge('u_fft.b','u_perf.t',''); C.edge('grid_ram.r.%.6f'%((3.5-.35+.0)/3.2),'u_demap.l','',[(6.5,3.5),(6.5,3.95+H/2)])
C.edge('u_demap.r','u_ber.l','2'); C.edge('ref_bit_ram.t','u_ber.b','')
C.edge('rx_ram.r','u_cpr.l','32'); C.edge('u_cpr.r','grid_ram.l'+gy(2.32),'48'); C.edge('rx_ram.b.0.3','u_sync.t.0.3','training')
C.edge('rx_ram.b.0.85','u_est.t.0.4','',[(.4+.85*W,2.95),(2.45+.4*W,2.95)]); C.edge('u_sync.r','u_est.l','offset',real=[],lp=(2.175,3.33))
C.edge('u_est.b','tap_ram.t','tap 80'); C.edge('tap_ram.r','u_cg.l.%.6f'%(.32/.9),'')
C.edge('grid_ram.b.0.3','u_cg.t.0.3','y'); C.edge('u_cg.t.0.7','grid_ram.b.0.7','u')
# ---------------------------------------------------------------- 3. packet_endpoint
P=Scene('packet_endpoint','packet_endpoint')
P.box('F',1.35,0,9.7,5.0,'packet_endpoint',kind='frame')
def p(k,x,y,t,sub='',kind='dp',w=1.75,h=.85): P.box(k,x,y,w,h,t,sub,kind)
p('udec',1.7,.75,'udec','cobs_dec'); p('buf',4.4,.75,'rbuf 1024 byte','+ thanh ghi header','reg'); p('ucrc',4.4,1.95,'ucrc','crc32')
p('chk',7.1,.75,'Kiểm tra gói','độ dài, CRC,\nversion, timeout','comb',h=2.05); p('uenc',1.7,3.6,'uenc','cobs_enc'); p('mux',5.0,3.6,'Ghép gói (FSM ph)','header → payload → CRC','comb',2.1); p('utcrc',8.2,3.6,'utcrc','crc32')
for k,x,y in (('byte vào',0,1.175),('byte ra',0,4.025),('req, payload',11.3,1.35),('err_code',11.3,2.2),('rsp, rb_data',11.3,3.25)): P.box(k,x,y-.18,1.15,.36,k,kind='port')
P.edge('byte vào.r','udec.l','',real=[('IN','udec')]); P.edge('udec.r','buf.l','8',real=[]); P.edge('udec.r.0.8','ucrc.l','8',[(3.9,.75+.68),(3.9,2.375)]); P.edge('buf.r','chk.l.%.6f'%(.425/2.05),'header',real=[]); P.edge('ucrc.r','chk.l.%.6f'%(1.625/2.05),'32',real=[])
P.edge('chk.r.%.6f'%(.6/2.05),'req, payload.l','req_valid',real=[],); P.edge('chk.r.%.6f'%(1.45/2.05),'err_code.l','err_pulse',real=[])
P.edge('rsp, rb_data.l','mux.t','',[(6.05,3.25)],real=[('IN','uenc'),('IN','utcrc')]); P.edge('mux.l','uenc.r','8',real=[]); P.edge('uenc.l','byte ra.r','',real=[('uenc','OUT')])
P.edge('mux.r.0.3','utcrc.l.0.3','8',real=[]); P.edge('utcrc.l.0.7','mux.r.0.7','32',real=[('utcrc','uenc')])
# ---------------------------------------------------------------- 4. cg_solver (with chan_apply)
G=Scene('cg_solver','cg_solver')
G.box('F',1.3,0,11.1,5.3,'cg_solver: giải (CᴴC + λI)u = Cᴴy',kind='frame')
G.box('u_chan',1.6,.6,4.5,3.0,'u_chan : chan_apply (nhân C hoặc Cᴴ)',kind='frame')
def g(k,x,y,t,sub='',kind='dp',w=1.45,h=.8): G.box(k,x,y,w,h,t,sub,kind)
g('chan.u_nco',1.9,1.15,'u_nco','phase_nco'); g('gain',4.3,1.15,'× gain, làm tròn','trọng số w','comb',1.55); g('chan.u_mac',4.3,2.45,'u_mac','complex_mac',w=1.55); g('rsum',1.9,2.45,'Làm tròn','về 24 bit','comb')
G.box('RAMS',7.0,.6,1.7,3.0,'RAM vector',kind='frame')
for i,k in enumerate(('r_ram','p_ram','q_ram','t_ram')): G.box(k,7.15,1.0+.63*i,1.4,.52,k,'',kind='reg')
g('u_alu',9.75,.6,'u_alu','vec_alu\nz = a ± k·b',w=1.6,h=1.1); g('u_dot',9.75,2.4,'u_dot','complex_mac\n|r|², pᴴq',w=1.6,h=.95); g('u_div',9.75,4.0,'u_div','fixed_div\nα, β',w=1.6,h=.95)
g('fsm',1.9,4.15,'FSM 14 trạng thái','B → INIT → [FWD → ADJ → LAM → DIVA → UPU → UPR → TEST → DIVB → UPP]','comb',6.5,.75)
G.box('tap_ram',0,1.35,1.05,.4,'tap_ram',kind='port'); G.box('y',0,2.65,1.05,.4,'grid: y',kind='port'); G.box('u',12.65,.95,1.05,.4,'grid: u',kind='port')
G.edge('tap_ram.r','chan.u_nco.l','',real=[('IN','u_chan')]); G.edge('chan.u_nco.r','gain.l','cos, sin',real=[]); G.edge('gain.b','chan.u_mac.t','w',real=[]); G.edge('chan.u_mac.l','rsum.r','',real=[])
G.edge('y.r','u_chan.l.%.6f'%(2.25/3),'',real=[('IN','u_chan')])
G.edge('u_chan.r.0.3','RAMS.l.0.3','r, q, t',real=[('u_chan','r_ram'),('u_chan','q_ram'),('u_chan','t_ram')]); G.edge('RAMS.l.0.7','u_chan.r.0.7','p, t',real=[('p_ram','u_chan'),('t_ram','u_chan')])
G.edge('RAMS.r.0.1','u_alu.l.%.6f'%(.3/1.1),'a, b',real=[('r_ram','u_alu'),('p_ram','u_alu'),('q_ram','u_alu')]); G.edge('u_alu.l.%.6f'%(.8/1.1),'RAMS.r.%.6f'%(.8/3),'z',real=[('u_alu','r_ram'),('u_alu','p_ram'),('u_alu','q_ram')])
G.edge('u_alu.r','u.l','',real=[('u_alu','OUT')]); G.edge('u_alu.b','u_dot.t','z'); G.edge('u_dot.b','u_div.t','tổng 64 bit',real=[]); G.edge('u_div.r','u_alu.r.0.85','k',[(11.75,4.475),(11.75,.6+1.1*.85)])
# ---------------------------------------------------------------- 5. frame_sync + channel_estimator
S=Scene('frame_sync, channel_estimator','channel_estimator')
S.box('F',2.0,1.75,9.1,3.55,'u_est : channel_estimator',kind='frame')
def e(k,x,y,t,sub='',kind='dp',w=1.8,h=.85): S.box(k,x,y,w,h,t,sub,kind)
e('rx',0,.4,'rx_ram','16 xung training','reg',1.45); e('sync',2.3,.4,'u_sync : frame_sync','E(d) = Σ|y|², ngưỡng 3W','dp',2.6); 
e('dly',2.3,2.3,'Thanh ghi trễ','xung trước z(k−1)','reg'); e('u_mac',5.1,2.3,'u_mac','complex_mac\nΣ conj(a)·z',h=1.1); e('sel',8.1,2.2,'Chọn path','16E > max(3W, 4096)\ntối đa 4','comb',2.6,.95)
e('u_nco',2.3,4.0,'u_nco','phase_nco'); e('u_ang',8.1,3.3,'u_ang','vec_angle (CORDIC)',w=2.6,h=.75); e('rnd',8.1,4.25,'Làm tròn gain','về Q2.14','comb',2.6,.75)
S.box('off',8.1,.625,1.6,.4,'offset → u_cpr',kind='port'); S.box('tap',11.45,2.9,1.2,.5,'tap_ram',kind='reg')
S.edge('rx.r','sync.l','32',real=[]); S.edge('rx.b','dly.l','32',[(.725,2.725)],real=[]); S.edge('dly.r','u_mac.l.%.6f'%(.425/1.1),'a, z',real=[]); S.edge('u_nco.r','u_mac.b','cos, sin',[(6.0,4.425)],lp=(4.9,4.425))
S.edge('sync.r','off.l','',real=[]); S.edge('sync.b.%.6f'%(2.3/2.6),'F.t.%.6f'%(2.6/9.1),'offset',real=[])
S.edge('u_mac.r.%.6f'%(.375/1.1),'sel.l.%.6f'%(.475/.95),'E(d)',real=[]); S.edge('u_mac.r.0.6','u_ang.l','c',[(7.6,2.3+.66),(7.6,3.675)]); S.edge('u_mac.r.0.85','rnd.l','Σ',[(7.3,2.3+1.1*.85),(7.3,4.625)],real=[])
S.edge('u_ang.b','u_nco.b','phase_inc',[(9.4,4.15),(7.0,4.15),(7.0,5.1),(3.2,5.1)],real=[],lp=(5.2,5.1))
S.edge('sel.r.%.6f'%(.475/.95),'tap.t','delay',[(12.05,2.675)],real=[],lp=(11.3,2.675)); S.edge('u_ang.r','tap.b.0.3','',[(11.45+.36,3.675)],real=[]); S.edge('rnd.r','tap.b.0.7','gain',[(11.45+.84,4.625)],real=[],lp=(11.5,4.625))
SCENES=[T,C,P,G,S]

def full():
    """Every scene on one page, each instance once."""
    f=Scene('Toàn bộ RTL','')
    for s,ox,oy in ((T,1.0,.8),(P,15.2,.95),(C,1.3,7.3),(G,16.2,7.5),(S,16.2,14.0)):
        pre=s.name+'/'
        for k,b in s.B.items(): f.B[pre.replace('.','')+k.replace('.','-')]=(b[0]+ox,b[1]+oy,*b[2:])
        def ren(a):
            for k in sorted(s.B,key=len,reverse=True):
                if a.startswith(k+'.') and a[len(k)+1] in 'lrtb': return pre.replace('.','')+k.replace('.','-')+a[len(k):]
        for a,b,l,v,r,lp in s.E: f.E.append((ren(a),ren(b),l,[(x+ox,y+oy) for x,y in v],r,lp and (lp[0]+ox,lp[1]+oy)))
    return f
# box keys with a dot (chan.u_nco) need the longest match
_a=Scene.anchor
def anchor(s,a):
    for k in sorted(s.B,key=len,reverse=True):
        if a.startswith(k+'.') and a[len(k)+1] in 'lrtb':
            side,*f=a[len(k)+1:].split('.',1); f=float(f[0]) if f else .5
            x,y,w,h=s.B[k][:4]
            return k,{'l':(0,f),'r':(1,f),'t':(f,0),'b':(f,1)}[side],(x+w*{'l':0,'r':1}.get(side,f),y+h*{'t':0,'b':1}.get(side,f))
    raise KeyError(a)
Scene.anchor=anchor

def drawio(scenes,path,K=100):
    out=[]
    for i,s in enumerate(scenes):
        x0,y0,x1,y1=s.extent(); ox,oy=-x0+.3,-y0+.9; cells=[]; ids={}
        fs=15 if i==0 else 14
        def cell(v,st,x,y,w,h):
            cid=f'c{len(cells)+2}'; cells.append(f'<mxCell id="{cid}" value={quoteattr(v)} style="{st}" vertex="1" parent="1"><mxGeometry x="{(x+ox)*K:.0f}" y="{(y+oy)*K:.0f}" width="{w*K:.0f}" height="{h*K:.0f}" as="geometry"/></mxCell>'); return cid
        cell(html.escape(f'{i+1}. {s.name}'),'text;html=1;align=left;verticalAlign=middle;fontSize=26;fontStyle=1;',x0,y0-.75,9,.5)
        for k,(x,y,w,h,t,sub,kind) in sorted(s.B.items(),key=lambda q:(q[1][6]!='frame',-q[1][2])):
            f,l=COL[kind]
            if kind=='frame': st=f'rounded=0;whiteSpace=wrap;html=1;fillColor=none;strokeColor=#{l};dashed=1;verticalAlign=top;align=left;spacingLeft=8;spacingTop=2;fontStyle=1;fontSize={fs+1};'; v=html.escape(t)
            else:
                st=f'rounded={int(kind!="port")};arcSize=8;whiteSpace=wrap;html=1;fillColor=#{f};strokeColor=#{l};fontSize={fs-2};'
                v=f'<b style="font-size:{fs}px">{html.escape(t)}</b>' if kind!='port' else html.escape(t)
                if sub: v+='<br>'+html.escape(sub).replace('\n','<br>')
            ids[k]=cell(v,st,x,y,w,h)
        for e in s.E:
            (a,fa,_),(b,fb,_),p=s.path(e); mx,my=s.mid(p,e[5])
            st=f'endArrow=block;endFill=1;endSize=5;html=1;rounded=0;strokeColor=#333333;exitX={fa[0]:.4f};exitY={fa[1]:.4f};exitDx=0;exitDy=0;entryX={fb[0]:.4f};entryY={fb[1]:.4f};entryDx=0;entryDy=0;'
            pts=''.join(f'<mxPoint x="{(x+ox)*K:.0f}" y="{(y+oy)*K:.0f}"/>' for x,y in e[3])
            cells.append(f'<mxCell id="c{len(cells)+2}" style="{st}" edge="1" parent="1" source="{ids[a]}" target="{ids[b]}"><mxGeometry relative="1" as="geometry">'+(f'<Array as="points">{pts}</Array>' if pts else '')+'</mxGeometry></mxCell>')
            if e[2]:
                w=.085*len(e[2])+.1; cell(html.escape(e[2]),f'text;html=1;align=center;verticalAlign=middle;fontSize={fs-2};fillColor=#ffffff;spacing=0;',mx-w/2,my-.09,w,.18)
        out.append(f'<diagram id="p{i}" name={quoteattr(f"{i+1}. {s.name}")}><mxGraphModel grid="1" gridSize="10" page="1" pageWidth="{math.ceil((x1-x0+.6)*K)}" pageHeight="{math.ceil((y1-y0+1.3)*K)}"><root><mxCell id="0"/><mxCell id="1" parent="0"/>'+''.join(cells)+'</root></mxGraphModel></diagram>')
    open(path,'w',encoding='utf-8').write('<mxfile host="app.diagrams.net">\n'+'\n'.join(out)+'\n</mxfile>\n')

def check():
    """Arrows against the Verilog, and every instance of rtl/ drawn."""
    import rtltrace as t
    for s in SCENES:
        E=set(t.edges(s.module)); drawn=set()
        I=t.insts(s.module)
        for e in s.E:
            a,b=s.anchor(e[0])[0],s.anchor(e[1])[0]
            for q in (e[4] if e[4] is not None else [(a,b)]):
                assert q in E,('arrow not in RTL',s.name,q); drawn.add(q)
        missing=[k for k in I if k not in s.B]; assert not missing,(s.name,missing)
        print(s.name,'instances',len(I),'arrows',len(s.E),'checked',len(drawn),'| RTL links not drawn:',sorted(x for x in E if x not in drawn and 'IN' not in x and 'OUT' not in x and x[0]!=x[1]))
    assert set(t.insts('chan_apply'))=={'u_nco','u_mac'} and set(t.insts('otfs_rx'))=={'u_rows'}
if __name__=='__main__': check()
