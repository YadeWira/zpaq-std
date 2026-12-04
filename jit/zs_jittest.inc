/*
	zpaq-std: the tests of the JIT, only in a test build (-DZS_JITTEST). Included
	inside namespace libzpaq after ZPAQL::assemble and Predictor::assemble_p, the
	x86 ones (libzpaq) or the AArch64 ones (jit/zs_jit_a64.inc): the same tests
	run against either.
	  ZS_JITTEST=seed,count   HCOMP programs alone, with loops (zs_jittest)
	  ZS_JITFUZZ=seed,count   whole blocks: COMP, HCOMP, PCOMP (zs_jitfuzz)
	See test/jitfuzz/README.md.
*/
#ifdef ZS_JITTEST
/*
	The test of ZPAQL::assemble (a build with -DZS_JITTEST; ZS_JITTEST=seed,count
	in the environment runs it instead of the program): programs made at
	random, each run on the interpreter and on the code of the JIT with the
	same machine and the same input. Everything must be the same after
	each run: a, b, c, d, r, m, h, what OUT wrote, and an error if the other
	had one. Returns the number of programs that differ.
*/
static U32 zs_jt_rnd(U32& s) {s^=s<<13; s^=s>>17; s^=s<<5; return s;}
int zs_jittest(U32 seed, int count) {
  U32 rs=seed ? seed : 1;
  int bad=0, compared=0, errors=0, endless=0;
  for (int t=0; t<count; ++t) {
    // the program
    U8 prog[80];
    const int len=4+zs_jt_rnd(rs)%60;
    for (int i=0; i<len; ) {
      const U32 k=zs_jt_rnd(rs)%100;
      int op;
      if (k<3) op=zs_jt_rnd(rs)&255;                    // anything, errors too
      else if (k<6) op=255;                             // lj
      else if (k<16) {static const U8 j[3]={39,47,63}; op=j[zs_jt_rnd(rs)%3];}
      else if (k<20) op=57+2*(zs_jt_rnd(rs)%2)+(zs_jt_rnd(rs)%3==0);  // out, hash, hashd (and 58: error)
      else do op=zs_jt_rnd(rs)&255; while (iserr(op) || op==56 || op==255 || op==39 || op==47 || op==63);
      prog[i++]=op;
      if (op==255) {
        const int to=zs_jt_rnd(rs)%(len+2);
        if (i<len) prog[i++]=to&255;
        if (i<len) prog[i++]=to>>8;
      }
      else if (op==39 || op==47 || op==63) {
        if (i<len) prog[i++]=(zs_jt_rnd(rs)%25-12)&255;
      }
      else if (op%8==7) {
        if (i<len) prog[i++]=(zs_jt_rnd(rs)%4==0) ? zs_jt_rnd(rs)%34 : zs_jt_rnd(rs)&255;
      }
      else if (op<51 && (op%8==1 || op%8==2) && zs_jt_rnd(rs)%3==0) {  // a run of ++ or --
        for (int j=zs_jt_rnd(rs)%6; j>0 && i<len; --j) prog[i++]=op;
      }
    }
    prog[len-1]=56;  // halt
    const int hh=zs_jt_rnd(rs)%6, hm=zs_jt_rnd(rs)%8;
    ZPAQL z[2];
    for (int v=0; v<2; ++v) {
      ZPAQL& q=z[v];
      const int hsize=7+len+1+1-2+1;
      q.header.resize(hsize+300);
      q.header[0]=hsize&255, q.header[1]=hsize>>8;
      q.header[2]=hh, q.header[3]=hm;
      q.cend=8;            // n=0, COMP END
      q.hbegin=q.hend=q.cend+128;
      for (int i=0; i<len; ++i) q.header[q.hend++]=prog[i];
      q.header[q.hend++]=0;
      q.inith();
    }
    // the same machine in both
    U32 st=zs_jt_rnd(rs);
    for (int v=0; v<2; ++v) {
      U32 r2=st;
      ZPAQL& q=z[v];
      q.b=zs_jt_rnd(r2), q.c=zs_jt_rnd(r2), q.d=zs_jt_rnd(r2), q.f=zs_jt_rnd(r2)&1;
      if (zs_jt_rnd(r2)&1) q.b&=255, q.c&=255, q.d&=255;
      for (int i=0; i<256; ++i) q.r[i]=(zs_jt_rnd(r2)%3) ? zs_jt_rnd(r2)%40 : zs_jt_rnd(r2);
      for (size_t i=0; i<q.m.size(); ++i) q.m[i]=zs_jt_rnd(r2);
      for (size_t i=0; i<q.h.size(); ++i) q.h[i]=(zs_jt_rnd(r2)%3) ? zs_jt_rnd(r2)%40 : zs_jt_rnd(r2);
      if (zs_jt_rnd(r2)%4==0) q.bufptr=q.outbuf.isize()-1-zs_jt_rnd(r2)%20;  // OUT fills the buffer
    }
    bool differs=false;
    for (int k=0; k<6 && !differs; ++k) {
      const U32 input=(zs_jt_rnd(rs)%5==0) ? zs_jt_rnd(rs) : (zs_jt_rnd(rs)&255);
      int e0=0, e1=0;
      z[0].passi=0, z[0].passimax=1;   // the interpreter, with a limit of steps
      try {z[0].run(input);}
      catch (std::exception& e) {e0=strstr(e.what(), "does not end") ? 2 : 1;}
      if (e0==2) {++endless; break;}   // never ends: nothing to compare
      if (getenv("ZS_JITTEST_V")) {    // which one hangs or dies
        printf("program %d input %d (%08x) hh %d hm %d:", t, k, input, hh, hm);
        for (int i=0; i<len; ++i) printf(" %d", prog[i]);
        printf("\n");
        fflush(stdout);
      }
      z[1].passimax=0;                 // the JIT
      try {z[1].run(input);}
      catch (std::exception& e) {e1=1;}
      ++compared;
      errors+=e0;
      // both failed: the block is lost either way, and the x86 JIT does not save the
      // registers on an error (it returns at once), so only the error is compared
      if (e0 && e1) break;
      differs=e0!=e1 || z[0].a!=z[1].a || z[0].b!=z[1].b || z[0].c!=z[1].c || z[0].d!=z[1].d
        || z[0].bufptr!=z[1].bufptr
        || memcmp(&z[0].r[0], &z[1].r[0], 256*4)
        || memcmp(&z[0].m[0], &z[1].m[0], z[0].m.size())
        || memcmp(&z[0].h[0], &z[1].h[0], z[0].h.size()*4)
        || memcmp(&z[0].outbuf[0], &z[1].outbuf[0], z[0].bufptr);
      if (differs) {
        ++bad;
        if (bad<=5) {
          printf("JITTEST differs: program %d input %d (%08x) err %d/%d a %08x/%08x b %08x/%08x c %08x/%08x d %08x/%08x bufptr %d/%d hh %d hm %d\n  ",
            t, k, input, e0, e1, z[0].a, z[1].a, z[0].b, z[1].b, z[0].c, z[1].c, z[0].d, z[1].d,
            z[0].bufptr, z[1].bufptr, hh, hm);
          for (int i=0; i<len; ++i) printf("%d ", prog[i]);
          printf("\n");
        }
      }
      if (e0) break;
    }
    z[0].bufptr=z[1].bufptr=0;  // nothing to flush
  }
  printf("JITTEST seed %u: %d programs, %d runs compared (%d of them ZPAQL errors), %d endless left out, %d DIFFERENT\n",
    seed, count, compared, errors, endless, bad);
  return bad;
}

/*
	zs_jitfuzz: whole blocks made at random. A COMP with components of every
	type and legal parameters, an HCOMP and a PCOMP made of random instructions,
	and random data. Each block is compressed with the JIT and with the
	interpreter (flagnojit), and the two archives must be the same byte for byte
	(or both must fail). Then the archive is decompressed both ways: the same
	output (or both fail), and without a PCOMP the output must be the input.

	Every program ends: jumps go forward only and always land on the start of an
	instruction, so the bytes run are the instructions made, and none goes back.
	Instructions that are not valid are in, now and then: both must fail.
*/
struct zs_jf_out: public Writer {
  std::string s;
  void put(int c) {s+=char(c);}
};
struct zs_jf_in: public Reader {
  const std::string& s;
  size_t p;
  zs_jf_in(const std::string& x): s(x), p(0) {}
  int get() {return p<s.size() ? U8(s[p++]) : -1;}
};
// a program of about len bytes ending in halt; pout = how often out is made (0..80)
static void zs_jf_prog(U32& rs, std::string& o, int len, int pout) {
  std::vector<int> start;       // where each instruction starts
  std::vector<int> jumps;       // where each jump starts
  std::vector<U8> p;
  while (int(p.size())<len-1) {
    const int k=int(zs_jt_rnd(rs)%100);
    int op;
    if (k<2) op=zs_jt_rnd(rs)&255;                      // anything: errors too
    else if (k<4) op=255;                               // lj
    else if (k<12) {static const U8 j[3]={39,47,63}; op=j[zs_jt_rnd(rs)%3];}
    else if (k<12+pout) op=57;                          // out
    else if (k<16+pout) op=59+(zs_jt_rnd(rs)&1);        // hash, hashd
    else do op=zs_jt_rnd(rs)&255; while (iserr(op) || op==56 || op==255 || op==39 || op==47 || op==63);
    start.push_back(int(p.size()));
    p.push_back(U8(op));
    if (op==255) {jumps.push_back(int(p.size())-1); p.push_back(0); p.push_back(0);}
    else if (op==39 || op==47 || op==63) {jumps.push_back(int(p.size())-1); p.push_back(0);}
    else if (op%8==7) p.push_back(U8((zs_jt_rnd(rs)%4==0) ? zs_jt_rnd(rs)%34 : zs_jt_rnd(rs)&255));
    else if (op<51 && (op%8==1 || op%8==2) && zs_jt_rnd(rs)%3==0) {  // a run of ++ or --
      for (int j=zs_jt_rnd(rs)%6; j>0; --j) {start.push_back(int(p.size())); p.push_back(U8(op));}
    }
    else if ((op==8 || op==16 || op==24 || op==32 || op==40 || op==48) && zs_jt_rnd(rs)%3==0) {
      start.push_back(int(p.size())); p.push_back(U8(op));  // swap twice (b<>a b<>a)
    }
  }
  start.push_back(int(p.size()));
  p.push_back(56);              // halt
  // the jumps: forward, to the start of an instruction (halt is always there)
  for (size_t i=0; i<jumps.size(); ++i) {
    const int at=jumps[i];
    const int op=p[at];
    const int next=at+(op==255 ? 3 : 2);
    std::vector<int> ok;
    for (size_t j=0; j<start.size(); ++j)
      if (start[j]>=next && (op==255 || start[j]-next<=127)) ok.push_back(start[j]);
    const int to=ok[zs_jt_rnd(rs)%ok.size()];
    if (op==255) p[at+1]=U8(to&255), p[at+2]=U8(to>>8);
    else p[at+1]=U8(to-next);
  }
  p.push_back(0);               // the end of the code
  o.assign((const char*)&p[0], p.size());
}
// the COMP: n components with legal parameters
static void zs_jf_comp(U32& rs, std::string& o, int n) {
  for (int i=0; i<n; ++i) {
    int t=1+zs_jt_rnd(rs)%9;
    if (i==0 && t>4) t=1+zs_jt_rnd(rs)%4;      // the first one has no inputs
    o+=char(t);
#define ZS_R(x) char(zs_jt_rnd(rs)%(x))
    switch (t) {
      case 1: o+=ZS_R(256); break;                                    // CONS c
      case 2: o+=ZS_R(17); o+=ZS_R(256); break;                       // CM s limit
      case 3: o+=ZS_R(13); break;                                     // ICM s
      case 4: o+=ZS_R(17); o+=ZS_R(19); break;                        // MATCH s b
      case 5: o+=ZS_R(i); o+=ZS_R(i); o+=ZS_R(256); break;            // AVG j k wt
      case 6: o+=ZS_R(13); o+=ZS_R(i); o+=ZS_R(i);                    // MIX2 s j k rate mask
              o+=ZS_R(256); o+=(zs_jt_rnd(rs)%4==0) ? char(255) : ZS_R(256); break;
      case 7: {const int j=zs_jt_rnd(rs)%i, m=1+zs_jt_rnd(rs)%(i-j);  // MIX s j m rate mask
              o+=ZS_R(11); o+=char(j); o+=char(m);
              o+=ZS_R(256); o+=(zs_jt_rnd(rs)%4==0) ? char(255) : ZS_R(256); break;}
      case 8: o+=ZS_R(11); o+=ZS_R(i); break;                         // ISSE s j
      case 9: {const int lim=zs_jt_rnd(rs)%256;                       // SSE s j start limit
              o+=ZS_R(13); o+=ZS_R(i);                                // (start <= limit*4)
              o+=char(zs_jt_rnd(rs)%(lim*4+1<256 ? lim*4+1 : 256)); o+=char(lim); break;}
    }
#undef ZS_R
  }
}
static void zs_jf_data(U32& rs, std::string& d) {
  const U32 k=zs_jt_rnd(rs)%20;
  size_t n;
  if (k==0) n=0;
  else if (k<5) n=1+zs_jt_rnd(rs)%16;
  else if (k<18) n=50+zs_jt_rnd(rs)%3000;
  else n=10000+zs_jt_rnd(rs)%60000;
  d.resize(n);
  const int kind=zs_jt_rnd(rs)%4;
  static const char txt[]="the quick brown fox jumps over the lazy dog. ";
  for (size_t i=0; i<n; ++i) {
    U32 c;
    if (kind==0) c=zs_jt_rnd(rs);                                                  // noise
    else if (kind==1) c=U8(txt[(i*7+zs_jt_rnd(rs)%3)%45]);                         // text
    else if (kind==2) c=(zs_jt_rnd(rs)%8) ? (i>0 ? U8(d[i-1]) : 0) : zs_jt_rnd(rs); // runs
    else c=(i<64 || zs_jt_rnd(rs)%5==0) ? zs_jt_rnd(rs)%4 : U8(d[i-1-zs_jt_rnd(rs)%64]);  // repeats
    d[i]=char(c);
  }
}
// compress (block = the binary header, with its size first); returns 0 ok, 1 failed
static int zs_jf_compress(bool nojit, const std::string& block, const std::string& pcomp,
                          const std::string& data, std::string& out, std::string& msg) {
  const bool keep=flagnojit;
  flagnojit=nojit;
  int e=0;
  zs_jf_out w;
  try {
    Compressor c;
    zs_jf_in in(data);
    c.setOutput(&w);
    c.startBlock(block.c_str());
    c.startSegment("f", 0);
    c.setInput(&in);
    if (pcomp.size()) c.postProcess(pcomp.data(), int(pcomp.size()));
    else c.postProcess(0, 0);
    c.compress();
    c.endSegment(0);
    c.endBlock();
  }
  catch (std::exception& x) {e=1; msg=x.what();}
  flagnojit=keep;
  out.swap(w.s);
  return e;
}
static int zs_jf_decompress(bool nojit, const std::string& arc, std::string& out, std::string& msg) {
  const bool keep=flagnojit;
  flagnojit=nojit;
  int e=0;
  zs_jf_out w;
  try {
    Decompresser d;
    zs_jf_in in(arc);
    d.setInput(&in);
    d.setNativeShortcut(false);
    if (!d.findBlock()) error("no block");
    if (!d.findFilename()) error("no segment");
    d.readComment();
    d.setOutput(&w);
    d.decompress();
    d.readSegmentEnd();
  }
  catch (std::exception& x) {e=1; msg=x.what();}
  flagnojit=keep;
  out.swap(w.s);
  return e;
}
static void zs_jf_show(const char* what, int t, const std::string& block, const std::string& pcomp,
                       size_t datalen, U32 dataseed) {
  printf("JITFUZZ differs (%s): case %d, data %u bytes (data seed %u)\n  block:", what, t, unsigned(datalen), dataseed);
  for (size_t i=0; i<block.size(); ++i) printf(" %d", U8(block[i]));
  printf("\n  pcomp:");
  for (size_t i=0; i<pcomp.size(); ++i) printf(" %d", U8(pcomp[i]));
  printf("\n");
  fflush(stdout);
}
int zs_jitfuzz(U32 seed, int count) {
  U32 rs=seed ? seed : 1;
  for (int i=0; i<8; ++i) zs_jt_rnd(rs);  // small seeds: mix them first
  int bad=0, cfail=0, dfail=0, withp=0;
  std::map<std::string, int> why;  // the errors of the blocks that failed both ways
  const bool verbose=getenv("ZS_JITFUZZ_V")!=0;
  for (int t=0; t<count; ++t) {
    // the header: hh hm ph pm n, the COMP, END, the HCOMP
    const int n=(zs_jt_rnd(rs)%10==0) ? 0 : 1+zs_jt_rnd(rs)%8;
    std::string comp, hcomp, pcomp;
    zs_jf_comp(rs, comp, n);
    zs_jf_prog(rs, hcomp, 2+zs_jt_rnd(rs)%70, 3);
    const bool usep=zs_jt_rnd(rs)%3==0;
    if (usep) {zs_jf_prog(rs, pcomp, 2+zs_jt_rnd(rs)%60, 25); ++withp;}
    std::string h;
    h+=char(zs_jt_rnd(rs)%9);   // hh
    h+=char(zs_jt_rnd(rs)%11);  // hm
    h+=char(zs_jt_rnd(rs)%7);   // ph
    h+=char(zs_jt_rnd(rs)%11);  // pm
    h+=char(n);
    h+=comp;
    h+=char(0);                 // COMP END
    h+=hcomp;                   // the HCOMP, with its END (hsize counts it)
    std::string block;
    block+=char(h.size()&255);
    block+=char(h.size()>>8);
    block+=h;
    std::string data;
    const U32 dataseed=rs;
    zs_jf_data(rs, data);
    if (verbose) zs_jf_show("before", t, block, pcomp, data.size(), dataseed);
    std::string a0, a1, m0, m1;
    const int e0=zs_jf_compress(true, block, pcomp, data, a0, m0);
    const int e1=zs_jf_compress(false, block, pcomp, data, a1, m1);
    if (e0!=e1 || (!e0 && a0!=a1)) {
      if (++bad<=5) {
        zs_jf_show("compression", t, block, pcomp, data.size(), dataseed);
        printf("  interpreter err %d %s, JIT err %d %s, archives %u/%u bytes\n",
          e0, m0.c_str(), e1, m1.c_str(), unsigned(a0.size()), unsigned(a1.size()));
      }
      continue;
    }
    if (e0) {++cfail; ++why[m0]; continue;}
    std::string o0, o1;
    const int d0=zs_jf_decompress(true, a0, o0, m0);
    const int d1=zs_jf_decompress(false, a0, o1, m1);
    // without a PCOMP the block must come back as it was (that is not the JIT: both ways)
    if (d0!=d1 || (!d0 && o0!=o1) || (!usep && (d0 || o0!=data))) {
      if (++bad<=5) {
        zs_jf_show("decompression", t, block, pcomp, data.size(), dataseed);
        printf("  interpreter err %d %s, JIT err %d %s, out %u/%u bytes, data %u\n",
          d0, m0.c_str(), d1, m1.c_str(), unsigned(o0.size()), unsigned(o1.size()), unsigned(data.size()));
      }
      continue;
    }
    if (d0) {++dfail; ++why[m0];}
  }
  for (std::map<std::string, int>::iterator i=why.begin(); i!=why.end(); ++i)
    printf("JITFUZZ  failed both ways %5d: %s\n", i->second, i->first.c_str());
  printf("JITFUZZ seed %u: %d blocks (%d with a PCOMP), %d failed to compress both ways, %d failed to decompress both ways, %d DIFFERENT\n",
    seed, count, withp, cfail, dfail, bad);
  return bad;
}
#endif // corresponds to #ifdef (#ifdef ZS_JITTEST)
