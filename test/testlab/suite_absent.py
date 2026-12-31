#!/usr/bin/env python3
# suite_absent.py <zpaq-std> [wine]: a source folder that is not there; what stays in the archive? Last line: MALOS 0
import subprocess,sys,os,shutil,tempfile
Z=[os.path.abspath(sys.argv[1])]+sys.argv[2:]; Z=Z[1:]+[Z[0]] if len(Z)>1 else Z
B=tempfile.mkdtemp(); mal=0
def w(p,s):
    os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w').write(s)
def run(a,cwd):
    r=subprocess.run(Z+a+['-nomore'],cwd=cwd,stdin=subprocess.DEVNULL,stdout=subprocess.PIPE,stderr=subprocess.STDOUT); return r.returncode,r.stdout.decode('utf-8','replace')
def lista(d):
    _,o=run(['l','x.zpaq'],d); return o
def caso(nombre,args,borra,quedan,sefue,rc,aviso,extra=None,pre=None):
    """quedan/sefue: nombres que deben / no deben estar en la última versión"""
    global mal
    d=os.path.join(B,nombre); 
    w(d+'/disco/src/a.txt','uno'); w(d+'/disco/src/sub/b.txt','dos'); w(d+'/disco/src/sub/k.dat','kk'); w(d+'/otro/c.txt','tres'); w(d+'/solo.txt','s'); w(d+'/srcs/z.txt','z')
    args=[a.replace('@',d) for a in args]
    r1,o1=run(['a','x.zpaq']+args,d); antes=lista(d)
    for b in borra: 
        p=os.path.join(d,b); shutil.rmtree(p) if os.path.isdir(p) else os.remove(p)
    if pre: pre(d)
    r2,o2=run(['a','x.zpaq']+args+(extra or []),d); l=lista(d)
    err=[]
    for q in quedan:
        if q not in antes: err.append('la prueba no guardó '+q)
        if q not in l: err.append('falta '+q)
    for q in sefue:
        if q not in antes: err.append('la prueba no guardó '+q)
        if q in l: err.append('sigue '+q)
    if (r2!=0)!=rc: err.append('rc=%d'%r2)
    if ('is not there:' in o2)!=aviso: err.append('aviso=%s'%('is not there:' in o2))
    # repetir no debe cambiar nada; lo que queda se extrae
    r3,o3=run(['x','x.zpaq','-to','sal'],d)
    if r3: err.append('x rc=%d'%r3)
    mal+=bool(err); print(('MAL ' if err else 'ok  ')+nombre,'; '.join(err)); 
    if err: print('\n'.join('      '+s for s in o2.splitlines()[-12:]))
S=['src/a.txt','src/sub/b.txt','src/sub/k.dat']
caso('relativa',['disco/src'],['disco'],S,[],True,True)
caso('barra',['disco/src/'],['disco'],S,[],True,True)
caso('solo_la_carpeta',['disco/src'],['disco/src'],S,[],True,True)
caso('absoluta',['@/disco/src'],['disco'],S,[],True,True)
caso('dos_origenes',['disco/src','otro'],['disco'],S+['otro/c.txt'],[],True,True)
caso('dos_origenes_cambia_el_otro',['disco/src','otro'],['disco','otro/c.txt'],S,['otro/c.txt'],True,True,pre=lambda d:w(d+'/otro/n.txt','n'))
caso('to',['disco/src','-to','guardado'],['disco'],['guardado/a.txt','guardado/sub/b.txt'],[],True,True)
caso('to_absoluta',['@/disco/src/','-to','guardado/'],['disco'],['guardado/a.txt'],[],True,True)
caso('patron',['disco/src/*.txt'],['disco'],['src/a.txt'],[],True,True)
caso('ignore',['disco/src'],['disco'],S,[],False,True,extra=['-ignore'])
caso('madre_presente',['disco'],['disco/src/sub'],['src/a.txt'],['src/sub/b.txt'],False,False)
caso('vacia_a_proposito',['disco/src'],['disco/src'],[],S,False,False,pre=lambda d:os.makedirs(d+'/disco/src'))
caso('archivo_suelto',['solo.txt','otro'],['solo.txt'],['otro/c.txt'],['solo.txt'],True,False)
caso('patron_sin_nada',['otro/*.txt'],['otro/c.txt'],[],['otro/c.txt'],False,False)
caso('nombre_parecido',['disco/src','srcs'],['disco','srcs/z.txt'],S,['srcs/z.txt'],True,True)
caso('nodelete',['disco/src'],['disco'],S,[],True,False,extra=['-nodelete'])
caso('nunca_estuvo',['otro','noexiste'],[],['otro/c.txt'],[],True,False)
shutil.rmtree(B); print('MALOS',mal); sys.exit(mal>0)
