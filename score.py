"""Sunbearer • an orchestral miniature in D, with procedural Foley.
Run from project root. Requires Python 3.10+, NumPy, SciPy and ffmpeg.
The vendored CC0 single notes are documented in orchestra/README.md.
"""
import os, subprocess
from pathlib import Path
os.environ["OPENBLAS_NUM_THREADS"] = "1"
import numpy as np
from scipy import signal, interpolate
from scipy.io.wavfile import write

S = 48000
N = 124*S
rng = np.random.default_rng(311)
rand = rng.uniform
mix = np.zeros((2,N),np.float32)
room = np.zeros_like(mix)
tau = 2*np.pi
def tvec(d):
    return np.arange(round(d*S))/S
def env(x,*v):
    return np.interp(x,v[0::2],v[1::2])
def ease(x):
    return np.sin(np.clip(x,0,1)*np.pi/2)**2
def norm(s):
    return s/(s.std()+1e-10)
def filt(s,cut,mode='lowpass',order=2):
    return signal.sosfilt(signal.butter(order,cut,mode,fs=S,output='sos'),s)
def noise(t,lo,hi):
    return norm(filt(rng.standard_normal(len(t)),(lo,hi),'bandpass'))
def add(at,s,gain,pan=0,wet=.4):
    i=round(at*S)
    if i<0:s=s[-i:]; i=0
    j=min(N,i+len(s))
    if j<=i:return
    s=s[:j-i]*gain
    for side in range(2):
        y=s*np.sqrt(1+pan*(2*side-1))
        mix[side,i:j]+=y
        room[side,i:j]+=y*wet
def hz(key):return 440*2**((key-69)/12)
def tone(f,t):return np.sin(tau*f*t)
def bed(at,key,d,vol):
    t=tvec(d)
    u=t*hz(key)*tau
    v=.56*np.sin(u)+.43*np.sin(2.002*u)+.2*np.sin(3.001*u)+.12*np.sin(6.007*u)
    add(at,v*ease(t/.85)*ease((d-t)/1.7),vol,0,.2)

# Read the miniature sample bank in one pass via ffmpeg.
bank={}
for file in sorted(Path('orchestra').glob('*.flac')):
    name=file.stem
    raw=subprocess.check_output(['ffmpeg','-v','error','-i',str(file),'-f','f32le','-'])
    s=np.frombuffer(raw,dtype='<f4')
    inst=name[:2]
    if inst in ('dr','cy'):
        bank[name]={0:s/abs(s).max()}
    else:
        note=12*(int(name[3:])+(1 if inst=='hp' else 2))+'C D EF G A B'.index(name[2])
        if inst in ('vn','va'):s=s[7500:]
        if inst in ('sp','hp'):s=s/(s[:8000].std()*1.4)
        else:s=norm(s)
        bank.setdefault(inst,{})[note]=s

def play(inst,at,key,d,gain,attack=.19,tail=.44,pan=None,wet=.43):
    roots=bank[inst]
    n=min(roots,key=lambda i:abs(i-key))
    wave=roots[n]
    transient=inst in ('hp','sp') or len(inst)>2
    stretch=2**((key-n+rand(-.028,.028)+(.08 if inst=='hp' else 0))/12)
    start=0 if transient else rand(0,.13)
    d=min(d+tail,len(wave)/32000/stretch-start)
    t=tvec(d)
    y=np.interp((start+t)*32000*stretch,np.arange(len(wave)),wave)
    if transient:attack=.003
    y*=ease(t/attack)*ease((d-t)/tail)
    if not transient:y*=.76+.24*np.sin(np.pi*t/d)
    if pan is None:
        pan=dict(vc=.34,va=.13,vn=-.42,br=-.23,fl=.16,cb=.17,sp=.42,hp=-.28).get(inst,0)+rand(-.09,.09)
    add(at+rand(-.012,.012),y,gain,pan,wet)
def line(inst,at,pairs,gain):
    for note,d in pairs:
        if note:
            play(inst,at-.055,note,d+.03,gain*rand(.91,1.06),min(.25,d*.33),min(.43,.34*d))
        at+=d
def pluck(at,notes,gain,step=.5):
    for j,n in enumerate(notes):
        if n:
            play('hp',at+j*step-.03,n,2.65,gain*rand(.78,1.08),pan=rand(-.56,.35),wet=.65)
def chord(at,d,notes,g,attack=.7):
    for i,(inst,key,weight) in enumerate(zip(['cb','vc','va','vn','vn'],notes,[1,.78,.62,.52,.36])):
        if key:
            play(inst,at-.14+rand(-.05,.05),key,d,g*weight,attack,.8)
    bed(at-.23,notes[0] if notes[0]<34 else notes[0]-12,d+1.5,g*1.6)
def hit(at,v):
    play('drfff' if v>2 else 'drmp',at-.057,rand(-.6,.9),4,v,wet=.41)
    t=tvec(3)
    add(at,np.sin(tau*(36*t-1.25*np.exp(-19*t)))*ease(t/.034)*np.exp(-3.1*t),v*.46,0,.14)
def glass(at,key,gain):
    t=tvec(6)
    for detune,p in [(.999,-.4),(1.001,.4)]:
        y=sum(a*np.exp(-k*t)*tone(detune*hz(key)*r,t)
              for a,r,k in [(1,1,.86),(.41,2.001,1.87),(.18,2.69,3),(.07,5.03,5.8)])
        add(at,y*ease(t/.014)*ease(6-t),gain,p,.8)

# The five-note call, suspended above a changing pedal. A–G–E, D–A.
chord(1,5.35,[38,45,52,65],.119,1.92)
chord(6.25,5.65,[34,41,57,62],.155,1.36)
chord(12,3,[31,50,58,65],.17)
chord(15,2.81,[33,52,55,62],.136)
pluck(1.64,[50,57,64,69,67,0,64,0,62,0,0,69,0,0,0,65,64,62],.35,.75)
line('fl',6.62,[(69,1.68),(67,.77),(64,1.47),(62,2.85),(69,1.52),(67,1.13),(64,1.5)],.14)
pluck(12.05,[43,50,58,62,0,55,57],.251,.75)
glass(3.9,81,.11)
hit(18,1.66)

# Descent. The bottom octave drops away twice before we see the whale.
for at,n,g in [(18,26,.61),(23,24,.53),(28,22,.66),(33.7,19,.97),(39,21,.63),(43,26,.54)]:
    bed(at,n,7.2,g)
    play('vc',at,n+24,4.2,.143,1.55,.87,wet=.73)
for i,n in enumerate([81,76,74,69,67,64,62,57]):
    glass(20.2+1.54*i,n,.12+i*.009)
    if i%2:pluck(20.2+1.54*i,[n-12],.19)
hit(34,2.64)
for n in [38,45,50,52]:
    play('br',33.69+rand(-.1,.21),n,5.4,.166,1.3,1.85,wet=.68)
line('vc',39.1,[(57,1.8),(55,1),(52,1.7),(50,3.8)],.26)

# Eye; let the harmonics begin the reprise.
glass(47.34,74,.23)
pluck(48.35,[50,0,57,64,0,0,69,67,0,64,62],.28,.69)
chord(49.6,5.68,[34,53,57,62],.113,1.46)
line('fl',51.92,[(76,1.9),(74,.88),(69,1.95)],.143)
glass(54.8,81,.085)

# Contact. Delay the resolution of the suspended fourth until the touch.
for j,(keys,hp) in enumerate([
    ([31,50,58,65],[43,50,57,58,62,65]),
    ([36,43,55,64],[48,55,60,62,64,67]),
    ([33,52,57,62],[45,52,57,62,64,69])]):
    at=57+3*j
    chord(at,3,keys,.155+.034*j,.69)
    pluck(at,hp,.25+.049*j)
line('vc',57,[(50,1.5),(55,.75),(57,.75),(60,1.45),(62,.72),(64,.83),(64,2.31)],.206)
line('vn',59.89,[(67,1.61),(69,.75),(72,.75),(74,2.39)],.14)
for n in [50,57,62,69,76,81]:pluck(65.67+(n-50)*.0105,[n],.39)
glass(66,86,.23)
glass(66.08,74,.26)
hit(66,1.91)
chord(66,3.93,[26,45,53,64,69],.195,.43)

# Ascent in seven bars. An accelerating ostinato against the slow call.
bars=[
 ([34,41,57,62],[46,53,58,62,65,69,72,69]),
 ([36,43,55,64],[48,55,60,64,67,72,74,72]),
 ([38,45,53,65],[50,57,62,64,65,69,74,76]),
 ([33,52,57,64],[45,52,57,60,64,69,72,76]),
 ([34,41,53,62],[46,53,58,62,65,69,74,77]),
 ([31,50,58,65],[43,50,55,58,62,67,74,77]),
 ([33,52,55,62],[45,52,57,62,64,69,74,76])]
for i,(keys,hp) in enumerate(bars):
    at=70+3*i
    chord(at,3,keys,.202+.023*i,.45)
    pluck(at,hp,.29+.015*i,.375)
    hit(at,1.61+.173*i)
    for j in range(8):
        n=[0,1,1,0,2,1,0,1][j]
        if (j%2 and i<2) or (j==7 and i==6):continue
        play('sp',at+.375*j,hp[n]-12,.64,(.21+.023*i)*(.6 if j%2 else 1),tail=.15)
        if i>=4 and j in (3,6):hit(at+j*.375,1.07)
line('br',70,[(57,1.5),(55,.75),(52,.75),(50,1.5),(52,1.5),(57,3),(60,2.25),(57,.75),(62,3),(60,1.5),(58,1.5),(57,2.74)],.286)
line('vn',76,[(69,1.5),(67,.75),(64,.75),(62,1.5),(64,1.5),(69,1.5),(72,1.5),(74,2.25),(77,.75),(76,2.63)],.236)
play('cyroll2_cresc',86.99,-.18,3.58,.85,tail=.38)
hit(90.67,2.63)
glass(92.17,81,.109)

# Breach: the same call, now in a broad major register, to a Picardy third.
for i,keys in enumerate([[34,41,53,62,69],[36,43,55,64,67],[33,48,57,65,72],[31,50,58,65,74],[38,45,54,64,69]]):
    at=96+3*i
    chord(at,3 if i!=4 else 5,keys,.36 if i!=4 else .256,.275 if i==0 else .57)
    hit(at,[4.3,2.3,2.6,2.44,2.07][i])
    if i<4:
        play('br',at,keys[1]+12,3,.234)
        pluck(at,[keys[0]+12,keys[1]+12,keys[2]+12,keys[3]+12,keys[4]+12],.4,.19)
play('cyf',95.93,-1.5,5,1.8)
line('vn',96,[(81,1.53),(79,.75),(76,.72),(74,2.23),(76,.77),(81,2.24),(84,.76),(82,1.5),(79,1.5),(78,3.18)],.235)
line('br',96,[(57,1.53),(55,.75),(52,.72),(50,2.23),(52,.77),(57,2.24),(60,.76),(58,1.5),(55,1.5),(54,3.18)],.316)
line('fl',99,[(74,2.23),(76,.77),(81,2.24),(84,.76),(82,1.5),(79,1.5),(78,2.52),(76,1.31),(74,3)],.19)
glass(108,86,.17)
pluck(111.5,[50,57,64,69,67,0,64,0,62,0,0,74],.312,.786)
bed(113,38,8,.175)
glass(120.13,86,.095)

# Wind, spray, churning, and dissipating foam. Different time constants
# and slow amplitude turbulence in each frequency band model receding surf.
def wave(at,d,level,crest,water=False):
    t=tvec(d)
    x=t/d
    for p in [-.83,.83]:
        y=np.zeros_like(t)
        for i,(lo,hi,a) in enumerate([(30,109,.92),(97,570,.57),(410,2180,.35),(1500,9000,.18)]):
            if water and i==3:continue
            attack=crest*(1+i*.086)+rand(.001,.014)
            rough=1+.16*np.tanh(noise(t,.8,5+i*3))+.09*np.tanh(noise(t,11,62))
            e=ease(x/attack)*np.exp(-(2.4-.42*i)*np.maximum(0,x-attack))*ease((1-x)/.35)
            y+=a*rough*e*noise(t,lo,hi)
        add(at,y,level*.71,p,.2)
for args in [(-1.84,8,.182,.23),(2.84,7,.129,.35),(7.2,8.5,.155,.44),(12.3,5.85,.235,.86),
             (17.74,4.77,.535,.043,True),(22,8,.097,.4,True),(29,11,.18,.54,True),
             (36,11,.1,.26,True),(45,4,.126,.41,True),(50,9,.067,.55,True),
             (58,8.16,.167,.86,True),(66,5,.218,.08,True),(72,6,.163,.48,True),
             (79,8,.178,.4,True),(85.6,5.4,.231,.83,True),(95.74,8,.583,.063),
             (101.9,6,.299,.42),(106.6,8,.317,.23),(111,6,.14,.32),(116,7,.12,.37)]:
    wave(*args)

# Rising resonant water droplets, grouped into small pockets.
def bubbles(at,seconds,n,level,top):
    for j in range(n):
        x=rand()**1.65
        f=np.exp(rand(np.log(160),np.log(top)))
        d=rand(.047,.15)*np.sqrt(680/f)
        t=tvec(d)
        y=tone(f,t*(1+rand(.07,.48)*t/d))*np.exp(-t/d*6)*ease(t/.003)
        add(at+seconds*x,y,level*rand(.2,1)*(1-x)**.5,rand(-.96,.96),.4)
for args in [(17.98,3.73,217,.41,2900),(25.27,2.93,42,.115,1350),(34.1,4.6,68,.166,960),
             (47.18,2.7,46,.149,1560),(65.9,4.3,131,.293,2700),(75,12,182,.205,1920),
             (85.6,5.2,154,.27,2450),(96,3.47,178,.34,4300),(108,4.4,146,.213,3500)]:
    bubbles(*args)

# Vocal models: continuous pitch contours with mildly unstable overtones,
# separate air and pressure envelopes, and a widening delayed reflection.
def call(at,d,curve,vol,pan,bright=.4):
    t=tvec(d)
    x=t/d
    freq=interpolate.PchipInterpolator(np.linspace(0,1,len(curve)),curve)(x)
    freq*=1+.008*tone(4.7,t)+.005*tone(7.4,t)+.0014*noise(t,7,30)
    phi=tau*np.cumsum(freq)/S
    air=noise(t,80,630)
    y=np.sin(phi)+bright*(np.sin(2*phi+.23*air)*(.5+x)+.44*np.sin(3*phi+.37*air)+.16*np.sin(5*phi+.58*air))
    y*=ease(x/.13)*ease((1-x)/.37)*(.91+.09*tone(3,t)+.09*np.tanh(noise(t,.73,4.8)))
    add(at,y,vol,pan,.88)
    add(at+.427,y,vol*.237,-pan,.48)
    add(at+1.075,y,vol*.108,-pan,.7)
for args in [(2.8,.83,[770,1090,1040,792,624],.035,.62,.57),(3.61,.36,[841,1046,808],.025,.5,.35),
             (9.1,.92,[652,926,900,725,660],.031,-.36,.66),
             (26.35,3.65,[146,178,192,157,131,87],.176,-.71),
             (34.25,5.85,[63,73,78,112,98,59,51],.44,.24,.73),
             (41.12,3.18,[260,316,311,269,223,196],.164,.31,.28),
             (46.58,1.44,[83,89,81,56],.23,.22,.77),
             (55.24,3.13,[142,154,194,214,202,138],.194,-.21,.52),
             (66.27,3.71,[94,107,145,157,132,110],.343,.33,.54),
             (82,4.71,[111,149,192,187,174,112],.208,-.64),
             (92.56,2.36,[103,113,146,140,84],.12,.28,.26),
             (96.46,4.8,[82,101,140,151,109,72],.241,.15,.72),
             (113.18,2.9,[128,144,184,152,108],.138,-.54,.33),
             (116.92,1.87,[317,438,422,336,251],.094,.54,.31)]:
    call(*args)
# Stereo late field, two predelays and a different seeded room per side.
for i in range(2):
    t=tvec(5)
    ir=noise(t,110,6900)*np.exp(-1.68*t)*ease((t-.031)/.05)
    ir/=np.linalg.norm(ir)
    ir[int(S*.067+i*109)] += .32
    ir[int(S*.118-i*229)] -= .26
    wet=signal.oaconvolve(ir.astype('f'),room[i]*.7+room[1-i]*.3)[:N]
    mix[i]+=wet
    mix[i]=filt(mix[i],27,'highpass')
t=tvec(124)
mix*=ease(t/1.1)*ease((124-t)/3.2)
def report(x):
    print('peak',np.max(np.abs(x)), 'rms',x.std())
    print('per-second dB')
    y=20*np.log10(x.reshape(2,124,-1).std((0,2))+1e-9)
    for j in range(0,124,10):print(j,y[j:j+10].round(1))
report(mix)
mix=.89*np.tanh(mix*.282)
report(mix)
Path('build').mkdir(exist_ok=True)
write('build/score.render.wav',S,(mix.T*32767).astype('<i2'))
os.replace('build/score.render.wav','build/score.wav')
