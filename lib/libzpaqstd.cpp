/// libzpaqstd: zpaq-std's compressor as a library, a stream in, a stream out.
///
///   int zpaqstd_run(int argc, char **argv, intptr_t in, intptr_t out, intptr_t err);
///   const char *zpaqstd_version(void);
///
/// argv (no program name):  c [-m<0..5>[<block>]] [-ma:<codec>:<level>] [-t<threads>]   compress in -> out
///                          d [-t<threads>]                         decompress in -> out
/// d with one thread keeps one block in memory at most; with more, a block and its data for each thread.
/// -progress (c and d): "PROGRESS <done> <read>" lines on err, see Avanzamento. The output is the same.
/// -mem<MiB> (c and d): fewer threads than -t when they would not fit in that memory. The output is the same.
/// in, out, err: POSIX file descriptors, Windows HANDLEs. They are closed before
/// the function returns. Nothing is ever read twice and nothing seeks: the input
/// can be a pipe of any length.
/// Returns 0 right, 1 bad arguments, 2 read or write error, 3 out of memory,
/// 4 damaged data. It never ends the process; the text of an error goes to err.
/// Calls at the same time from several threads are fine (lib_par.c): nothing of a call is kept where
/// another one writes (see libzpaq::error and zs_contaram under ZPAQSTD_LIB in zpaq-std.cpp).
///
/// What is written is a standard ZPAQ stream (level 2, streaming format): any
/// zpaq reads it. Its last block has no data: it says how many blocks and bytes
/// there were (see FINE), and d refuses a stream without it. The bytes depend on the method and the block size only, never
/// on the number of threads.
///
/// The whole program is in this file (zpaq-std.cpp is one translation unit): only
/// libzpaq is used here, none of the commands.

#define ZPAQSTD_LIB /// (see franzVSS: nothing of COM while the library is loaded)
#define main zpaqstd_program_main_not_used
#include "../zpaq-std.cpp"
#undef main

#include <chrono>
#include <condition_variable>
#include <deque>
#include <future>
#include <memory>

#if defined(_WIN32)
#define ZPAQSTD_API extern "C" __declspec(dllexport)
#else
#define ZPAQSTD_API extern "C" __attribute__((visibility("default")))
#endif

namespace zslib
{
struct errore_io
{
	const char *cosa;
};

#ifdef _WIN32
typedef HANDLE maniglia;
static int leggi(maniglia h, char *buf, int n)
{
	DWORD letti= 0;
	if (!ReadFile(h, buf, (DWORD)n, &letti, NULL))
	{
		const DWORD e= GetLastError();
		if ((e == ERROR_BROKEN_PIPE) || (e == ERROR_HANDLE_EOF))
			return 0;
		return -1;
	}
	return (int)letti;
}
static bool scrivi(maniglia h, const char *buf, size_t n)
{
	while (n > 0)
	{
		DWORD fatti= 0;
		const DWORD ora= (n > (1u << 20)) ? (1u << 20) : (DWORD)n;
		if ((!WriteFile(h, buf, ora, &fatti, NULL)) || (fatti == 0))
			return false;
		buf+= fatti;
		n-= fatti;
	}
	return true;
}
static void chiudi(maniglia h)
{
	if ((h != NULL) && (h != INVALID_HANDLE_VALUE))
		CloseHandle(h);
}
#else
typedef int maniglia;
static int leggi(maniglia h, char *buf, int n)
{
	for (;;)
	{
		const ssize_t r= ::read(h, buf, (size_t)n);
		if ((r < 0) && (errno == EINTR))
			continue;
		return (int)r;
	}
}
static bool scrivi(maniglia h, const char *buf, size_t n)
{
	while (n > 0)
	{
		const ssize_t r= ::write(h, buf, n);
		if (r < 0)
		{
			if (errno == EINTR)
				continue;
			return false;
		}
		if (r == 0)
			return false;
		buf+= r;
		n-= (size_t)r;
	}
	return true;
}
static void chiudi(maniglia h)
{
	if (h >= 0)
		::close(h);
}
#endif

static void dillo(maniglia i_err, const std::string &i_testo)
{
	const std::string t= "zpaqstd: " + i_testo + "\n";
	scrivi(i_err, t.data(), t.size());
}

/// -progress: "PROGRESS <done> <read>\n" on err, every half second at most and once at the end, each
/// line in one write. c: done = the input bytes of the blocks already written, read = the input bytes
/// read. d: done = the bytes written to out, read = the input bytes read. Only err: out is the same
struct Avanzamento
{
	maniglia h;
	bool attivo;
	const int64_t *letti; /// d: what the reader has read
	std::chrono::steady_clock::time_point ultimo;
	Avanzamento(maniglia i_h, bool i_attivo) : h(i_h), attivo(i_attivo), letti(NULL), ultimo(std::chrono::steady_clock::now()) {}
	void segna(int64_t i_fatti, int64_t i_letti, bool i_sempre= false)
	{
		if (!attivo)
			return;
		const std::chrono::steady_clock::time_point ora= std::chrono::steady_clock::now();
		if ((!i_sempre) && (ora - ultimo < std::chrono::milliseconds(500)))
			return;
		ultimo= ora;
		const std::string t= "PROGRESS " + itos(i_fatti) + " " + itos(i_letti) + "\n";
		scrivi(h, t.data(), t.size()); /// a progress line that cannot be written is not an error of the work
	}
	void scritti(int64_t i_fatti, bool i_sempre= false)
	{
		segna(i_fatti, letti ? *letti : 0, i_sempre);
	}
};

/// the input, read ahead in pieces
class Lettore : public libzpaq::Reader
{
	maniglia h;
	std::vector<char> buf;
	int pos, len;
	bool fine;
	bool carica()
	{
		if (fine)
			return false;
		const int r= leggi(h, &buf[0], (int)buf.size());
		if (r < 0)
			throw errore_io{"read error"};
		if (r == 0)
		{
			fine= true;
			return false;
		}
		letti+= r;
		pos= 0;
		len= r;
		return true;
	}

public:
	int64_t letti;
	Lettore(maniglia i_h) : h(i_h), buf(1 << 18), pos(0), len(0), fine(false), letti(0) {}
	int get()
	{
		if ((pos >= len) && (!carica()))
			return -1;
		return (unsigned char)buf[pos++];
	}
	int read(char *o_buf, int n)
	{
		int fatti= 0;
		while (fatti < n)
		{
			if ((pos >= len) && (!carica()))
				break;
			const int ora= std::min(n - fatti, len - pos);
			memcpy(o_buf + fatti, &buf[pos], (size_t)ora);
			pos+= ora;
			fatti+= ora;
		}
		return fatti;
	}
};

/// the output, with the SHA-1 of what goes through (d: against the one of the segment)
class Scrittore : public libzpaq::Writer
{
	maniglia h;
	std::vector<char> buf;
	size_t n;
	Avanzamento *av; /// d: how much is out

public:
	int64_t scritti;
	Scrittore(maniglia i_h, Avanzamento *i_av= NULL) : h(i_h), buf(1 << 18), n(0), av(i_av), scritti(0) {}
	void flush()
	{
		if (n > 0)
		{
			if (!scrivi(h, &buf[0], n))
				throw errore_io{"write error"};
			scritti+= (int64_t)n;
			n= 0;
			if (av)
				av->scritti(scritti);
		}
	}
	void put(int c)
	{
		if (n == buf.size())
			flush();
		buf[n++]= (char)c;
	}
	void write(const char *i_buf, int i_n)
	{
		if ((size_t)i_n >= buf.size())
		{
			flush();
			if (!scrivi(h, i_buf, (size_t)i_n))
				throw errore_io{"write error"};
			scritti+= i_n;
			if (av)
				av->scritti(scritti);
			return;
		}
		if (n + (size_t)i_n > buf.size())
			flush();
		memcpy(&buf[n], i_buf, (size_t)i_n);
		n+= (size_t)i_n;
	}
};

typedef std::unique_ptr<libzpaq::StringBuffer> blocco;

/// The last block of a stream: no data, and in its comment how many blocks there were, how many bytes,
/// and the SHA-1 of the SHA-1 of each block in their order. A zpaq reads it as nothing. d asks for it:
/// a block of ZPAQ says nowhere that it is the last one, and a stream cut between two blocks, or with
/// its first bytes gone, would decode to less data with no error.
static const char FINE[]= "zpaqstd-end:";
struct catena
{
	int64_t blocchi, byte;
	libzpaq::SHA1 sha;
	catena() : blocchi(0), byte(0) {}
	void aggiungi(const char *i_sha20, int64_t i_byte)
	{
		blocchi++;
		byte+= i_byte;
		sha.write(i_sha20, 20);
	}
	std::string testo()
	{
		const char *r= sha.result();
		char hx[41];
		for (int q= 0; q < 20; ++q)
			snprintf(hx + 2 * q, 3, "%02x", (unsigned)(unsigned char)r[q]);
		return std::string(FINE) + itos(blocchi) + ":" + itos(byte) + ":" + hx;
	}
};
struct blocco_fatto
{
	blocco dati;
	std::string sha;
	int64_t byte;
};

/// one block. With a -ma codec: what the program does (ma_comprimir_con): the codec's output and its
/// ZPAQL decoder when the codec makes the block smaller, the block with the -m method when it does not
static blocco_fatto comprimi_blocco(blocco i_dati, std::string i_metodo, std::string i_ma, int i_malivello)
{
	blocco_fatto f;
	f.byte= (int64_t)i_dati->size();
	libzpaq::SHA1 sha;
	sha.write(i_dati->c_str(), f.byte);
	f.sha.assign(sha.result(), 20);
	f.dati.reset(new libzpaq::StringBuffer(i_dati->size() / 2 + 4096));
	std::string etichetta;
	if (!i_ma.empty())
		ma_comprimir_con(*i_dati, i_metodo, etichetta, i_ma, i_malivello);
	libzpaq::compressBlock(i_dati.get(), f.dati.get(), i_metodo.c_str(), "", etichetta.empty() ? NULL : etichetta.c_str(), true);
	return f;
}

/// -ma:lz4, lz4hc, lz4f and lzav: what the program writes for them (ma_alias_m6m7), the methods L and V of
/// compressBlock: the codec's output with its frozen ZPAQL decoder, or the block stored when the codec
/// does not make it smaller. lz4 1-4 fast with that acceleration, 5-12 HC; lz4hc HC, lz4f fast; lzav 0
/// fast, 1 the higher ratio
static bool ma_lz4lzav(const std::string &i_ma)
{
	return (i_ma == "lz4") || (i_ma == "lz4hc") || (i_ma == "lz4f") || (i_ma == "lzav");
}
static std::string metodo_lz4lzav(const std::string &i_ma, int i_malivello, int i_blocco)
{
	if (i_ma == "lzav")
		return "V" + itos(i_blocco) + (i_malivello >= 1 ? "h" : "");
	const int livello= (i_malivello < 1) ? 1 : i_malivello;
	const bool hc= (i_ma == "lz4hc") || ((i_ma == "lz4") && (livello >= 5));
	return "L" + itos(i_blocco) + (hc ? "h" : "a") + itos(livello);
}

/// -mem at c: the memory of a thread, measured (2.22.1, peak of the process) as times the block: level 0
/// 2, levels 1-4 6.5, a -ma codec 7, level 5 12 and 110 MiB (its model does not grow with the block)
static int thread_per_mem(int i_thread, int64_t i_mem, int i_livello, int i_blocco, bool i_ma)
{
	if (i_mem <= 0)
		return i_thread;
	const int64_t k10= i_ma ? 70 : (i_livello == 0) ? 20 : (i_livello == 5) ? 120 : 65;
	const int64_t uno= ((k10 << (20 + i_blocco)) / 10) + (((i_livello == 5) && (!i_ma)) ? ((int64_t)110 << 20) : 0);
	const int64_t n= (i_mem - (int64_t)(20 << 20)) / uno;
	return (int)std::max((int64_t)1, std::min((int64_t)i_thread, n));
}
static void comprimi(maniglia i_in, maniglia i_out, int i_livello, int i_blocco, int i_thread, std::string i_ma, int i_malivello, Avanzamento &io_av)
{
	const size_t grande= ((size_t)1 << (20 + i_blocco)) - 4096;
	std::string metodo= std::string(1, (char)('0' + i_livello)) + itos(i_blocco);
	if (ma_lz4lzav(i_ma))
	{
		metodo= metodo_lz4lzav(i_ma, i_malivello, i_blocco);
		i_ma.clear();
	}
	Scrittore fuori(i_out);
	std::deque<std::future<blocco_fatto> > coda;
	catena tutto;
	bool finito= false;
	std::vector<char> pezzo(1 << 18);
	int64_t letti= 0, fatti= 0;
	while (!finito)
	{
		blocco dati(new libzpaq::StringBuffer(grande));
		size_t presi= 0;
		while (presi < grande)
		{
			const int vuole= (int)std::min(pezzo.size(), grande - presi);
			const int r= leggi(i_in, &pezzo[0], vuole);
			if (r < 0)
				throw errore_io{"read error"};
			if (r == 0)
			{
				finito= true;
				break;
			}
			dati->write(&pezzo[0], r);
			presi+= (size_t)r;
			letti+= r;
			io_av.segna(fatti, letti);
		}
		if (presi > 0)
		{
			if (i_thread <= 1)
				coda.push_back(std::async(std::launch::deferred, comprimi_blocco, std::move(dati), metodo, i_ma, i_malivello));
			else
				coda.push_back(std::async(std::launch::async, comprimi_blocco, std::move(dati), metodo, i_ma, i_malivello));
		}
		while ((!coda.empty()) && ((coda.size() >= (size_t)i_thread) || finito))
		{
			blocco_fatto b= coda.front().get();
			coda.pop_front();
			tutto.aggiungi(b.sha.data(), b.byte);
			fuori.write(b.dati->c_str(), (int)b.dati->size());
			fatti+= b.byte;
			io_av.segna(fatti, letti);
		}
	}
	libzpaq::StringBuffer vuoto, ultimo;
	libzpaq::compressBlock(&vuoto, &ultimo, "00", "", tutto.testo().c_str(), true);
	fuori.write(ultimo.c_str(), (int)ultimo.size());
	fuori.flush();
	io_av.segna(fatti, letti, true);
}

struct errore_dati
{
	const char *cosa;
};

/// A -ma block by its codec instead of by its ZPAQL program (zstd: 30 MB/s by the program, hundreds by
/// the codec). The same rule as the program's reader (the chain after "LZ5 decompress segment data" in
/// zpaq-std.cpp, to keep in step with this table): only with zpaq-std's tag in the comment and the very
/// decoder zpaq-std writes in the block (PostProcessor::shortcut); then the segment is what the codec
/// wrote, after what its ZPAQL decoder wants in front of it.
struct nativo
{
	const char *tag;   /// "zpaqstd-ma2:<tag>:<level>:<original>"
	const char *codec; /// zs_get()
	int davanti;	   /// bytes in front of the codec's stream: -1 ppmd's header, -2 kanzi's
};
static const nativo NATIVI[]= {
	{"zstd", "zstd", 0}, {"bzip3", "bzip3", 0}, {"bsc", "bsc", libzpaq::ZPAQBSC_PREFIJO}, {"lzh10", "lzh", 0},
	{"brotli", "brotli", libzpaq::ZPAQBROTLI_PREFIJO}, {"lz6seq", "lz6seq", 0}, {"lz6hc2", "lz6hc2", 0}, {"lzfse", "lzfse", 0},
	{"bzip2", "bzip2", 0}, {"bz2", "bz2", 0}, {"zxc9", "zxc", 4}, {"lizard", "lizard", 4}, {"hs", "hs", 0},
	{"deflate", "deflate", 4}, {"snappy", "snappy", 0}, {"flzma2", "flzma2", 4}, {"uflzma2", "uflzma2", 4},
	{"lzma", "lzma", 0}, {"lz6", "lz6", 0}, {"lz5-lz6", "lz6", 0}, {"lz5", "lz5", 0}, {"lz5hc", "lz5", 0},
	{"lz5f", "lz5", 0}, {"ppmd", "ppmd", -1}, {"kanzi", "kanzi", -2}};
static const nativo *nativo_di(const std::string &i_tag)
{
	for (size_t i= 0; i < sizeof(NATIVI) / sizeof(NATIVI[0]); i++)
		if (i_tag == NATIVI[i].tag)
			return &NATIVI[i];
	return NULL;
}
/// "…zpaqstd-ma2:<tag>:<level>:<original>…" of a comment
static bool nativo_etichetta(const std::string &i_commento, std::string &o_tag, int64_t &o_orig)
{
	const size_t p= i_commento.find("zpaqstd-ma2:");
	if (p == std::string::npos)
		return false;
	const size_t a= p + 12;
	const size_t b= i_commento.find(':', a);
	const size_t c= (b == std::string::npos) ? b : i_commento.find(':', b + 1);
	if (c == std::string::npos)
		return false;
	o_tag= i_commento.substr(a, b - a);
	o_orig= 0;
	size_t q= c + 1;
	if ((q >= i_commento.size()) || (!isdigit((unsigned char)i_commento[q])))
		return false;
	for (; (q < i_commento.size()) && isdigit((unsigned char)i_commento[q]) && (o_orig < ((int64_t)1 << 40)); q++)
		o_orig= o_orig * 10 + (i_commento[q] - '0');
	return (o_orig > 0) && (o_orig <= 0x7fffffff);
}
/// false: not what the codec wrote
static bool nativo_decodifica(const nativo &i_n, const unsigned char *i_src, size_t i_len, char *o_dst, int64_t i_orig)
{
	const zs_codec *zc= zs_get(i_n.codec);
	if (zc == NULL)
		return false;
	size_t davanti= 0;
	int param= 0;
	if (i_n.davanti == -1)
	{
		/// ppmd: order, memory, size
		if (i_len <= (size_t)libzpaq::ZPAQPPMD_CABECERA)
			return false;
		const unsigned order= i_src[0];
		const unsigned mem= (unsigned)i_src[1] | ((unsigned)i_src[2] << 8) | ((unsigned)i_src[3] << 16) | ((unsigned)i_src[4] << 24);
		const int64_t n= (int64_t)((unsigned)i_src[5] | ((unsigned)i_src[6] << 8) | ((unsigned)i_src[7] << 16) | ((unsigned)i_src[8] << 24));
		if ((order < 2) || (order > 64) || (mem == 0) || ((mem & 0xFFFFF) != 0) || (n != i_orig))
			return false;
		davanti= (size_t)libzpaq::ZPAQPPMD_CABECERA;
		param= (int)(order | ((mem >> 20) << 8));
	}
	else if (i_n.davanti == -2)
	{
		/// kanzi: size, level, the dictionary from level 3 on
		if (i_len < 6)
			return false;
		uint64_t hsz= 0;
		for (int i= 0; i < 4; i++)
			hsz|= (uint64_t)i_src[i] << (8 * i);
		if ((int64_t)hsz != i_orig)
			return false;
		davanti= (i_src[4] >= 3) ? 5 + (size_t)libzpaq::ZPAQKANZI_DICT_LEN : 5;
		param= i_src[4];
	}
	else
		davanti= (size_t)i_n.davanti;
	if (i_len < davanti + 1)
		return false;
	const long long r= zc->decompress(i_src + davanti, i_len - davanti, o_dst, (size_t)i_orig, param);
	if (r == ZS_ERR_MEMORY)
		throw std::bad_alloc();
	return r == i_orig;
}

/// what a run of blocks gave: the SHA-1 and the size of each one, and the last block if it was there
struct letto
{
	std::vector<std::string> sha;
	std::vector<int64_t> byte;
	bool fine;
	std::string finetesto;
	double memoria;		///< the most a block's model asks for (ZPAQL::memory), for -mem
	bool nativo;		///< a block decoded by its codec, not by its ZPAQL
	letto() : fine(false), memoria(0), nativo(false) {}
};
/// every block of i_in to i_out. Throws errore_testo for what is damaged
struct errore_testo
{
	std::string cosa;
};
class Conta : public libzpaq::Writer
{
	libzpaq::Writer *w;

public:
	int64_t n;
	Conta(libzpaq::Writer *i_w) : w(i_w), n(0) {}
	void put(int c)
	{
		n++;
		w->put(c);
	}
	void write(const char *buf, int len)
	{
		n+= len;
		w->write(buf, len);
	}
};
static void leggi_blocchi(libzpaq::Reader *i_in, libzpaq::Writer *i_out, letto &o_letto)
{
	Conta conta(i_out);
	libzpaq::Decompresser d;
	d.setInput(i_in);
	d.setOutput(&conta);
	double memoria= 0;
	while (d.findBlock(&memoria))
	{
		if (memoria > o_letto.memoria)
			o_letto.memoria= memoria;
		while (d.findFilename())
		{
			if (o_letto.fine)
				throw errore_testo{"damaged data: a block after the last one"};
			libzpaq::SHA1 sha;
			libzpaq::StringBuffer commento;
			const int64_t prima= conta.n;
			d.readComment(&commento);
			const std::string c(commento.c_str(), commento.size());
			char atteso[21]= {0};
			std::string suo;
			std::string tag;
			int64_t orig= 0;
			const nativo *nat= (nativo_etichetta(c, tag, orig) && zs_native_ok(c)) ? nativo_di(tag) : NULL;
			d.setMaTag(c.find("zpaqstd-ma2:") != std::string::npos);
			if (nat == NULL)
			{
				/// a block of zpaq, or a -ma one by its own ZPAQL program, as any zpaq does it
				d.setNativeShortcut(false);
				d.setSHA1(&sha);
				d.decompress();
				d.readSegmentEnd(atteso);
				suo.assign(sha.result(), 20);
			}
			else
			{
				/// the segment to memory: the codec's stream if the block has zpaq-std's decoder (then the
				/// codec decodes it), the data already if it has another one (its ZPAQL ran)
				libzpaq::StringBuffer seg;
				o_letto.nativo= true;
				d.setNativeShortcut(true);
				d.setOutput(&seg);
				d.setSHA1(&sha);
				d.decompress();
				d.readSegmentEnd(atteso);
				d.setOutput(&conta);
				d.setNativeShortcut(false);
				if ((int64_t)seg.size() == orig)
				{
					suo.assign(sha.result(), 20);
					conta.write(seg.c_str(), (int)seg.size());
				}
				else
				{
					std::string dati((size_t)orig, 0);
					if (!nativo_decodifica(*nat, (const unsigned char *)seg.c_str(), seg.size(), &dati[0], orig))
						throw errore_testo{"damaged data: a block does not decode"};
					libzpaq::SHA1 sha2;
					sha2.write(dati.data(), orig);
					suo.assign(sha2.result(), 20);
					conta.write(dati.data(), (int)orig);
				}
			}
			if ((!atteso[0]) || (memcmp(atteso + 1, suo.data(), 20) != 0))
				throw errore_testo{"damaged data: the checksum of a block is not the stored one"};
			const size_t p= c.find(FINE);
			if (p != std::string::npos)
			{
				if (conta.n != prima)
					throw errore_testo{"damaged data: the last block has data"};
				o_letto.fine= true;
				o_letto.finetesto= c.substr(p);
			}
			else
			{
				o_letto.sha.push_back(suo);
				o_letto.byte.push_back(conta.n - prima);
			}
		}
	}
}
/// the blocks read, in their order, against what the last block says
struct verifica
{
	catena tutto;
	bool fine;
	std::string finetesto;
	verifica() : fine(false) {}
	void aggiungi(letto &i_l)
	{
		if (fine && ((!i_l.sha.empty()) || i_l.fine))
			throw errore_testo{"damaged data: a block after the last one"};
		for (size_t i= 0; i < i_l.sha.size(); i++)
			tutto.aggiungi(i_l.sha[i].data(), i_l.byte[i]);
		if (i_l.fine)
		{
			fine= true;
			finetesto= i_l.finetesto;
		}
	}
	void chiudi()
	{
		if (!fine)
			throw errore_testo{(tutto.blocchi == 0) ? "damaged data: not a stream of zpaqstd" : "damaged data: the stream is cut (its last block is missing)"};
		if (finetesto != tutto.testo())
			throw errore_testo{"damaged data: blocks are missing, or not in their order"};
	}
};
static void decomprimi(maniglia i_in, maniglia i_out, Avanzamento &io_av)
{
	Lettore dentro(i_in);
	io_av.letti= &dentro.letti;
	Scrittore fuori(i_out, &io_av);
	letto l;
	verifica v;
	try
	{
		leggi_blocchi(&dentro, &fuori, l);
	}
	catch (const errore_testo &)
	{
		fuori.flush();
		throw;
	}
	fuori.flush();
	v.aggiungi(l);
	v.chiudi();
	io_av.scritti(fuori.scritti, true);
}

/// d with threads. A block says nowhere how long it is, so the input is cut where a block begins: the
/// 13 bytes that every block written here (and by zpaq) starts with, and "zPQ" after them. Each piece
/// is decoded in memory by a thread and written in its order. If those 16 bytes ever turn up inside a
/// block, its two pieces do not decode by themselves: a piece that fails is joined to the next one and
/// decoded again, so the cut is never trusted.
struct pezzo_fuori
{
	bool bene;
	std::string errore;
	blocco dati;
	letto l;
};
/// a piece read where it is, without a copy
struct LettoreStringa: public libzpaq::Reader
{
	const std::string &s;
	size_t p;
	LettoreStringa(const std::string &i_s) : s(i_s), p(0) {}
	int get() { return (p < s.size()) ? (unsigned char)s[p++] : -1; }
	int read(char *i_buf, int i_n)
	{
		const size_t k= std::min((size_t)i_n, s.size() - p);
		memcpy(i_buf, s.data() + p, k);
		p+= k;
		return (int)k;
	}
};
/// i_riserva: the room for what the piece decodes to, when it is known (the size of the first block),
/// so the buffer is not grown by doubling
static pezzo_fuori decomprimi_pezzo(std::shared_ptr<std::string> i_pezzo, size_t i_riserva)
{
	pezzo_fuori r;
	r.bene= false;
	try
	{
		LettoreStringa dentro(*i_pezzo);
		r.dati.reset(new libzpaq::StringBuffer(i_riserva ? i_riserva : i_pezzo->size() * 2 + 4096));
		leggi_blocchi(&dentro, r.dati.get(), r.l);
		r.bene= true;
	}
	catch (const std::bad_alloc &)
	{
		throw;
	}
	catch (const errore_testo &e)
	{
		r.errore= e.cosa;
	}
	catch (const std::exception &e)
	{
		r.errore= std::string("damaged data: ") + e.what();
	}
	return r;
}
/// -mem: what is always there besides the blocks (the library, the stacks, the reading)
static const int64_t MEM_FISSA= (int64_t)20 << 20;
/// the head of a piece's first block, without decoding it: what its model asks for (ZPAQL::memory) and
/// the size of its data, the first number of the segment's comment (every block of zpaq-std and of zpaq
/// has it). False when the piece does not start that way: then the first piece is decoded alone
static bool sbircia(const std::string &i_pezzo, double &o_memoria, int64_t &o_byte, bool &o_nativo)
{
	try
	{
		LettoreStringa r(i_pezzo);
		libzpaq::Decompresser d;
		d.setInput(&r);
		double m= 0;
		if ((!d.findBlock(&m)) || (!d.findFilename()))
			return false;
		libzpaq::StringBuffer commento;
		d.readComment(&commento);
		const std::string c(commento.c_str(), commento.size());
		std::string tag;
		int64_t orig= 0;
		o_memoria= m;
		o_byte= atoll(c.c_str());
		o_nativo= nativo_etichetta(c, tag, orig) && zs_native_ok(c) && (nativo_di(tag) != NULL);
		return o_byte > 0;
	}
	catch (...)
	{
		return false;
	}
}
/// the threads that fit in i_mem. A thread: the model, what it decodes to (twice with a codec: its
/// stream and the data), its piece and the next one being read; and a quarter more, plus 4 MiB: what the
/// heap of each thread keeps (measured with -m1 and -m3)
static int thread_per_mem_d(int i_thread, int64_t i_mem, double i_memoria, size_t i_riserva, bool i_nativo, size_t i_pezzo)
{
	int64_t uno= (int64_t)i_memoria + (int64_t)i_riserva * (i_nativo ? 3 : 1) + 2 * (int64_t)i_pezzo;
	uno+= uno / 4 + ((int64_t)4 << 20);
	const int64_t n= (i_mem - MEM_FISSA) / std::max(uno, (int64_t)1);
	return (int)std::max((int64_t)1, std::min((int64_t)i_thread, n));
}
static void decomprimi_thread(maniglia i_in, maniglia i_out, int i_thread, int64_t i_mem, Avanzamento &io_av)
{
	static const char firma[]= "\x37\x6b\x53\x74\xa0\x31\x83\xd3\x8c\xb2\x28\xb0\xd3zPQ";
	const size_t lfirma= 16;
	int64_t letti_tutti= 0;
	io_av.letti= &letti_tutti;
	Scrittore fuori(i_out, &io_av);
	struct lavoro
	{
		std::shared_ptr<std::string> pezzo;
		std::future<pezzo_fuori> esito;
	};
	std::deque<lavoro> coda;
	std::string acc;
	std::vector<char> letti(1 << 18);
	bool finito= false;
	verifica v;
	size_t cerca= 1;
	/// the head of the first piece tells the model's memory and the size of the blocks: the room of each
	/// output, and with -mem the threads that fit. If it cannot be read so, the first piece is decoded alone
	int attivi= (i_mem > 0) ? 1 : i_thread;
	bool stimato= (i_mem <= 0);
	size_t riserva= 0;
	while ((!finito) || (!coda.empty()) || (!acc.empty()))
	{
		/// the next piece: up to where another block begins, or all that is left
		std::shared_ptr<std::string> pezzo;
		while ((!pezzo) && ((!finito) || (!acc.empty())))
		{
			size_t dove= std::string::npos;
			if (acc.size() >= cerca + lfirma)
			{
				const char *inizio= acc.data();
				const char *fine= inizio + acc.size();
				const char *fine_firma= firma + lfirma;
				const char *q= std::search(inizio + cerca, fine, (const char *)firma, fine_firma);
				if (q != fine)
					dove= (size_t)(q - acc.data());
				else
					cerca= acc.size() - lfirma + 1;
			}
			if (dove != std::string::npos)
			{
				pezzo.reset(new std::string(acc, 0, dove));
				acc.erase(0, dove);
				cerca= 1;
			}
			else if (finito)
			{
				pezzo.reset(new std::string());
				pezzo->swap(acc);
				cerca= 1;
			}
			else
			{
				const int r= leggi(i_in, &letti[0], (int)letti.size());
				if (r < 0)
					throw errore_io{"read error"};
				if (r == 0)
					finito= true;
				else
				{
					acc.append(&letti[0], (size_t)r);
					letti_tutti+= r;
				}
			}
		}
		if (pezzo && (riserva == 0) && (coda.empty()))
		{
			double m= 0;
			int64_t b= 0;
			bool nat= false;
			if (sbircia(*pezzo, m, b, nat))
			{
				riserva= (size_t)b + 65536;
				if (!stimato)
				{
					attivi= thread_per_mem_d(i_thread, i_mem, m, riserva, nat, pezzo->size());
					stimato= true;
				}
			}
		}
		if (pezzo)
		{
			lavoro l;
			l.pezzo= pezzo;
			l.esito= std::async(std::launch::async, decomprimi_pezzo, pezzo, riserva);
			coda.push_back(std::move(l));
		}
		/// write what is ready, in order: when the threads are all taken, or nothing is left to read
		while ((!coda.empty()) && ((coda.size() >= (size_t)attivi) || (!pezzo)))
		{
			pezzo_fuori r= coda.front().esito.get();
			std::shared_ptr<std::string> suo= coda.front().pezzo;
			coda.pop_front();
			while (!r.bene)
			{
				/// not a whole block by itself? With the piece after it (already cut, or still to read)
				std::shared_ptr<std::string> dopo;
				if (!coda.empty())
				{
					coda.front().esito.wait();
					dopo= coda.front().pezzo;
					coda.pop_front();
				}
				else if ((!acc.empty()) || (!finito))
				{
					while (!finito)
					{
						const int n= leggi(i_in, &letti[0], (int)letti.size());
						if (n < 0)
							throw errore_io{"read error"};
						if (n == 0)
							finito= true;
						else
						{
							acc.append(&letti[0], (size_t)n);
							letti_tutti+= n;
						}
					}
					dopo.reset(new std::string());
					dopo->swap(acc);
					cerca= 1;
				}
				if ((!dopo) || dopo->empty())
				{
					fuori.flush();
					throw errore_testo{r.errore};
				}
				std::shared_ptr<std::string> insieme(new std::string(*suo));
				insieme->append(*dopo);
				suo= insieme;
				r= decomprimi_pezzo(suo, riserva);
			}
			fuori.write(r.dati->c_str(), (int)r.dati->size());
			v.aggiungi(r.l);
			if (!r.l.byte.empty())
			{
				int64_t b= 0;
				for (size_t i= 0; i < r.l.byte.size(); i++)
					b= std::max(b, r.l.byte[i]);
				if (riserva == 0)
					riserva= (size_t)b + 65536;
				if (!stimato)
				{
					attivi= thread_per_mem_d(i_thread, i_mem, r.l.memoria, riserva, r.l.nativo, suo->size());
					stimato= true;
				}
			}
		}
	}
	fuori.flush();
	v.chiudi();
	io_av.scritti(fuori.scritti, true);
}
} // namespace zslib

ZPAQSTD_API const char *zpaqstd_version(void)
{
#ifdef ZS_NO_BZIP3
	return "zpaq-std " ZPAQSTD_VERSION " (zpaqfranz " ZPAQ_VERSION ") library 1, without bzip3";
#else
	return "zpaq-std " ZPAQSTD_VERSION " (zpaqfranz " ZPAQ_VERSION ") library 1";
#endif
}

static int zpaqstd_corri(int argc, char **argv, intptr_t i_in, intptr_t i_out, intptr_t i_err)
{
	using namespace zslib;
	const maniglia in= (maniglia)i_in, out= (maniglia)i_out, err= (maniglia)i_err;
	int rc= 0;
	try
	{
		char comando= 0;
		int livello= 1, blocco= -1, thread= 1, malivello= 0;
		std::string ma;
		bool progresso= false;
		int64_t mem= 0;
		bool male= (argc < 1) || (argv == NULL);
		for (int i= 0; (!male) && (i < argc); i++)
		{
			const std::string a= argv[i] ? argv[i] : "";
			if ((i == 0) && ((a == "c") || (a == "d")))
				comando= a[0];
			else if ((i > 0) && (a == "-progress"))
				progresso= true;
			else if ((i > 0) && (a.size() >= 5) && (a.size() <= 11) && (a.compare(0, 4, "-mem") == 0) && (a.find_first_not_of("0123456789", 4) == std::string::npos) && (atoll(a.c_str() + 4) > 0))
				mem= (int64_t)atoll(a.c_str() + 4) << 20;
			else if ((a.size() >= 3) && (a.compare(0, 2, "-m") == 0) && (a[2] >= '0') && (a[2] <= '5') && (a.find_first_not_of("0123456789", 2) == std::string::npos) && (a.size() <= 5))
			{
				livello= a[2] - '0';
				if (a.size() > 3)
					blocco= atoi(a.c_str() + 3);
			}
			else if ((a.size() >= 3) && (a.size() <= 5) && (a.compare(0, 2, "-t") == 0) && (a.find_first_not_of("0123456789", 2) == std::string::npos))
				thread= atoi(a.c_str() + 2);
			else if ((a.size() > 4) && (a.compare(0, 4, "-ma:") == 0))
			{
				/// -ma:<codec>:<level>, the level always given
				const size_t p= a.find(':', 4);
				const std::string lv= (p == std::string::npos) ? "" : a.substr(p + 1);
				ma= a.substr(4, (p == std::string::npos) ? std::string::npos : p - 4);
				if (ma == "lz6hc2") /// its name up to 2.24.0: lz6's hc v2 is -ma:lz6hc since 2.25.0 (the LZ5 v1.5 profile, -ma:lz6hc1)
					ma= "lz6hc";
				const std::string plug= zs_plugin_name(ma);
				const zs_codec *zc= (plug == "") ? NULL : zs_get(plug.c_str());
				if (lv.empty() || (lv.size() > 4) || (lv.find_first_not_of("0123456789") != std::string::npos) || (zc == NULL) || (ma == "sylz") || (ma == "sylzec") || ((ma.compare(0, 3, "lz4") == 0) && (!ma_lz4lzav(ma))))
					male= true;
				else
					malivello= atoi(lv.c_str());
			}
			else
				male= true;
		}
		if (blocco < 0)
			blocco= (livello <= 1) ? 4 : 6;
		if (male || (comando == 0) || (blocco > 11) || (thread < 1) || (thread > 256))
		{
			dillo(err, "usage: c [-m<0..5>[<block 0..11: 2^n MiB>]] [-ma:<codec>:<level>] [-t<threads>] [-mem<MiB>] [-progress] | d [-t<threads>] [-mem<MiB>] [-progress]");
			rc= 1;
		}
		else
		{
			Avanzamento av(err, progresso);
			if (comando == 'c')
				comprimi(in, out, livello, blocco, thread_per_mem(thread, mem, livello, blocco, !ma.empty()), ma, malivello, av);
			else if (thread <= 1)
				decomprimi(in, out, av);
			else
				decomprimi_thread(in, out, thread, mem, av);
		}
	}
	catch (const errore_io &e)
	{
		dillo(err, e.cosa);
		rc= 2;
	}
	catch (const errore_dati &e)
	{
		dillo(err, e.cosa);
		rc= 4;
	}
	catch (const errore_testo &e)
	{
		dillo(err, e.cosa);
		rc= 4;
	}
	catch (const std::bad_alloc &)
	{
		dillo(err, "out of memory");
		rc= 3;
	}
	catch (const std::exception &e)
	{
		dillo(err, std::string("damaged data: ") + e.what());
		rc= 4;
	}
	catch (...)
	{
		dillo(err, "unknown error");
		rc= 2;
	}
	chiudi(in);
	chiudi(out);
	chiudi(err);
	return rc;
}

#ifdef _WIN32
/// Windows: the work runs in a thread of the library, never in the caller's. mingw-w64's static runtime
/// keeps what C++ needs for each thread (exceptions, thread_local) in emulated TLS, freed when the thread
/// ends or the DLL goes; if the caller's thread had used it here (d throws and catches), the C++ streams'
/// destructor found it freed while the DLL was unloaded and wrote there: Windows 7 x64 ended the process
/// with a corrupted heap (0xC0000374) in one FreeLibrary out of three, and now and then at exit.
namespace zslib
{
struct chiamata
{
	int argc;
	char **argv;
	intptr_t in, out, err;
	int rc;
};
static DWORD WINAPI filo(LPVOID i_p)
{
	chiamata *c= (chiamata *)i_p;
	c->rc= zpaqstd_corri(c->argc, c->argv, c->in, c->out, c->err);
	return 0;
}
} // namespace zslib
#endif

ZPAQSTD_API int zpaqstd_run(int argc, char **argv, intptr_t i_in, intptr_t i_out, intptr_t i_err)
{
#ifdef _WIN32
	zslib::chiamata c= {argc, argv, i_in, i_out, i_err, 2};
	HANDLE h= CreateThread(NULL, (SIZE_T)16 << 20, zslib::filo, &c, 0, NULL);
	if (h == NULL)
	{
		static const char testo[]= "zpaqstd: cannot start a thread\n";
		DWORD fatti= 0;
		WriteFile((HANDLE)i_err, testo, (DWORD)(sizeof(testo) - 1), &fatti, NULL);
		CloseHandle((HANDLE)i_in);
		CloseHandle((HANDLE)i_out);
		CloseHandle((HANDLE)i_err);
		return 3;
	}
	WaitForSingleObject(h, INFINITE);
	CloseHandle(h);
	return c.rc;
#else
	return zpaqstd_corri(argc, argv, i_in, i_out, i_err);
#endif
}
