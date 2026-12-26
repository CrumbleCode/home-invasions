"""The two sounds of the alarm, made by us. -> assets/HomeInvasions/*.wav (they loop without a click)."""
import math,struct,wave
R=22050
def save(name,f,seconds):
    n=int(R*seconds); w=wave.open(f'assets/HomeInvasions/{name}.wav','wb'); w.setnchannels(1); w.setsampwidth(2); w.setframerate(R)
    w.writeframes(b''.join(struct.pack('<h',int(max(-1,min(1,f(i/R)))*26000)) for i in range(n))); w.close(); print(name,seconds,'s')
def beep(t):                                         # the box by the door: a short piezo beep every second
    if t>.09: return 0.
    e=min(1,t/.004,(.09-t)/.01); return e*(.7*math.sin(2*math.pi*2850*t)+.2*math.sin(2*math.pi*5700*t))
P=[0.]
def siren(t):                                        # a burglar alarm: up and down, four times a second
    f=2300+650*math.sin(2*math.pi*4*t); P[0]+=2*math.pi*f/R; s=math.sin(P[0]); return .62*math.tanh(2.2*s)+.12*math.sin(2*P[0])
save('beep',beep,1.0); save('siren',siren,2.0)
