/* libzpaqstd called from many threads at the same time: each call gives the same bytes as alone.
   lib_par <lib.so> <file> <threads> <rounds> [damaged]
   Each thread goes round a list of methods (c, then d, alone and with threads of its own) and checks
   the stream against the one of the first round and what comes back against the file. With "damaged",
   every third call of d gets a stream with a byte changed and has to answer 4 (the error paths at the
   same time as the right ones). Build with -fsanitize=thread to have ThreadSanitizer look at it.
   Windows (mingw, -static): lib_par.exe <zpaqstd.dll> ..., the same with HANDLEs.
   The library without bzip3 leaves -ma:bzip3 out. */
#define _GNU_SOURCE
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
static intptr_t apri_r(const char *n)
{
	return (intptr_t)CreateFileA(n, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, OPEN_EXISTING, 0, NULL);
}
static intptr_t apri_w(const char *n)
{
	return (intptr_t)CreateFileA(n, GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, CREATE_ALWAYS, 0, NULL);
}
#define unlink _unlink
#include <io.h>
#else
#include <dlfcn.h>
#include <fcntl.h>
#include <unistd.h>
static intptr_t apri_r(const char *n) { return open(n, O_RDONLY); }
static intptr_t apri_w(const char *n) { return open(n, O_WRONLY | O_CREAT | O_TRUNC, 0644); }
#endif
typedef int (*run_t)(int, char **, intptr_t, intptr_t, intptr_t);
static run_t run;
static const char *file;
static int rounds, damaged;
static char *orig;
static long long orig_len;
static const char *METHODS[][4]= {
	{"-m10", NULL}, {"-m22", "-t2", NULL}, {"-m31", NULL}, {"-m40", NULL}, {"-m00", NULL},
	{"-m10", "-ma:zstd:3", NULL}, {"-m10", "-ma:lzma:5", NULL}, {"-m10", "-ma:bsc:3", NULL},
	{"-m10", "-ma:kanzi:3", NULL}, {"-m10", "-ma:ppmd:6", NULL}, {"-m10", "-ma:brotli:5", "-t2", NULL},
	{"-m10", "-ma:zxc:3", NULL}, {"-m10", "-ma:flzma2:5", NULL}, {"-m10", "-ma:lz6:7", NULL}, {"-m10", "-ma:lz6hc2:9", NULL},
	{"-m10", "-ma:lz5:5", NULL}, {"-m10", "-ma:lzh:2", NULL}, {"-m10", "-ma:deflate:6", NULL},
	{"-m10", "-ma:lizard:12", NULL}, {"-m10", "-ma:bzip2:9", NULL}, {"-m10", "-ma:hs:8", NULL},
	{"-m10", "-ma:lzfse:1", NULL}, {"-m10", "-ma:snappy:1", NULL}, {"-m10", "-ma:uflzma2:4", NULL},
	{"-m10", "-ma:bzip3:5", NULL}, {"-m10", "-ma:lz:5", NULL}, {"-m10", "-ma:bz2:9", NULL},
	{"-m10", "-ma:lz4:3", NULL}, {"-m22", "-ma:lz4hc:9", NULL}, {"-m10", "-ma:lz4f:2", NULL}, {"-m10", "-ma:lzav:1", NULL},
	{"-m10", "-ma:lzav:0", "-t2", NULL}};
#define NM ((int)(sizeof(METHODS) / sizeof(METHODS[0])))
static char *firsts[NM];
static long long first_len[NM];
static pthread_mutex_t mu= PTHREAD_MUTEX_INITIALIZER;
static int bad, calls, nobzip3;

static char *slurp(const char *name, long long *o_len)
{
	FILE *f= fopen(name, "rb");
	if (!f)
		return NULL;
	fseek(f, 0, SEEK_END);
	*o_len= ftell(f);
	fseek(f, 0, SEEK_SET);
	char *b= malloc((size_t)*o_len + 1);
	if (fread(b, 1, (size_t)*o_len, f) != (size_t)*o_len)
		*o_len= -1;
	fclose(f);
	return b;
}
static void *worker(void *p)
{
	const int id= (int)(intptr_t)p;
	char z[512], o[512], e[512];
	snprintf(z, sizeof(z), "%s.%d.zpaq.tmp", file, id);
	snprintf(o, sizeof(o), "%s.%d.out.tmp", file, id);
	snprintf(e, sizeof(e), "%s.%d.err.tmp", file, id);
	for (int g= 0; g < rounds; g++)
		for (int k= 0; k < NM; k++)
		{
			const int m= (k + id * 7) % NM;
			if (nobzip3 && (strstr(METHODS[m][1] ? METHODS[m][1] : "", "bzip3") != NULL))
				continue;
			char *cargs[6]= {"c"};
			int nc= 1;
			for (int i= 0; METHODS[m][i]; i++)
				cargs[nc++]= (char *)METHODS[m][i];
			int rc= run(nc, cargs, apri_r(file), apri_w(z), apri_w(e));
			long long lz= 0, lo= 0;
			char *zz= slurp(z, &lz);
			int same= 0;
			pthread_mutex_lock(&mu);
			calls++;
			if (rc == 0)
			{
				if (firsts[m] == NULL)
				{
					firsts[m]= malloc((size_t)lz + 1);
					memcpy(firsts[m], zz, (size_t)lz);
					first_len[m]= lz;
				}
				same= (lz == first_len[m]) && (memcmp(zz, firsts[m], (size_t)lz) == 0);
			}
			pthread_mutex_unlock(&mu);
			const int spoil= damaged && (((g * NM + k + id) % 3) == 0) && (lz > 200);
			if (spoil)
			{
				zz[lz / 2]^= 0x55;
				FILE *f= fopen(z, "wb");
				fwrite(zz, 1, (size_t)lz, f);
				fclose(f);
			}
			char *dargs[2]= {"d", (id & 1) ? "-t3" : NULL};
			int rd= run(dargs[1] ? 2 : 1, dargs, apri_r(z), apri_w(o), apri_w(e));
			char *oo= slurp(o, &lo);
			const int back= (lo == orig_len) && (memcmp(oo, orig, (size_t)lo) == 0);
			/* a damaged byte the decoding never looks at (brotli's dictionary in front of its stream, which only
			   the block's ZPAQL program reads, when d decodes by the codec) gives the data back, checked by its SHA-1 */
			int wrong= spoil ? ((rc != 0) || (!same) || ((rd != 4) && !((rd == 0) && back))) : ((rc != 0) || (rd != 0) || (!same) || (!back));
			pthread_mutex_lock(&mu);
			calls++;
			if (wrong)
			{
				bad++;
				printf("thread %d round %d %s %s: c rc=%d d rc=%d same stream=%d same back=%d%s\n", id, g, METHODS[m][0], METHODS[m][1] ? METHODS[m][1] : "", rc, rd, same, back, spoil ? " (damaged)" : "");
			}
			pthread_mutex_unlock(&mu);
			free(zz);
			free(oo);
		}
	unlink(z);
	unlink(o);
	unlink(e);
	return NULL;
}
int main(int argc, char **argv)
{
	if (argc < 5)
		return 2;
#ifdef _WIN32
	HMODULE lib= LoadLibraryA(argv[1]);
	if (!lib)
	{
		fprintf(stderr, "LoadLibrary failed: %lu\n", GetLastError());
		return 2;
	}
	run= (run_t)(void *)GetProcAddress(lib, "zpaqstd_run");
	const char *(*ver)(void)= (const char *(*)(void))(void *)GetProcAddress(lib, "zpaqstd_version");
#else
	void *lib= dlopen(argv[1], RTLD_NOW);
	if (!lib)
	{
		fprintf(stderr, "%s\n", dlerror());
		return 2;
	}
	run= (run_t)dlsym(lib, "zpaqstd_run");
	const char *(*ver)(void)= (const char *(*)(void))dlsym(lib, "zpaqstd_version");
#endif
	printf("%s\n", ver());
	nobzip3= strstr(ver(), "without bzip3") != NULL;
	file= argv[2];
	const int nt= atoi(argv[3]);
	rounds= atoi(argv[4]);
	damaged= (argc > 5) && (strcmp(argv[5], "damaged") == 0);
	orig= slurp(file, &orig_len);
	if (!orig || (orig_len < 0))
		return 2;
	/* without bzip3 the library refuses -ma:bzip3 (1): then it is left out */
	pthread_t t[256];
	for (int i= 0; i < nt && i < 256; i++)
		pthread_create(&t[i], NULL, worker, (void *)(intptr_t)i);
	for (int i= 0; i < nt && i < 256; i++)
		pthread_join(t[i], NULL);
	printf("threads %d rounds %d calls %d bad %d\n", nt, rounds, calls, bad);
	return bad != 0;
}
