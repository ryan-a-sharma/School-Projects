// rysharma@pdx.edu

#include <crypt.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <unistd.h>

#include "thread_hash.h"

#define HELP \
	"help text\n" \
	"\t./thread_hash ...\n" \
	"\tOptions: i:o:d:hvt:n\n" \
	"\t\t-i file\t\tinput file name (required)\n" \
	"\t\t-o file\t\toutput file name (default stdout)\n" \
	"\t\t-d file\t\tdictionary file name (default stdout)\n" \
	"\t\t-t #\t\tnumber of threads_n to create (default 1)\n" \
	"\t\t-v\t\tenable verbose mode\n" \
	"\t\t-h\t\thelpful text\n"

#define BUF_SIZE 1024

//global variables
static char **passwds = NULL;	//-i option
static char **dict_in = NULL;	//-d option
static FILE *ifile_fp = NULL;	//-i file pointer
static FILE *dfile_fp = NULL;	//-d file pointer
static FILE *ofile_fp = NULL;	//-o file pointer
static int  alg_c[8]  = {0};	//count of the algorithms
static int  ifile_l   = 0;	//the length of the input file
static int  dfile_l   = 0;	//the length of the dictionary file	
static int  threads_n = 1;	//the number of threads

static int  verbose   = 0;

int    get_lc(FILE *fp); 					//from: https://stackoverflow.com/questions/12733105/c-function-that-counts-ifile_l-in-file
char   **alloc_a(int d1, int d2);				//allocates the array
void   free_a(char **a, int n);					//frees the array
void   init_a(char **a, int d1, int d2, FILE *fp);		//initialize the array
double elapsed_time(struct timeval *t0, struct timeval *t1);	//elapsed time
void   *decrypt(void *);					//decrypt function
int    get_next_line(void);					//get next line

int
main(int argc, char *argv[]) {
	char      *ifile_name = NULL;
	char      *dfile_name = NULL;
	char      *ofile_name = NULL;
	long      tid         = 0;
	pthread_t *threads    = NULL;
	struct timeval t0;
	struct timeval t1;


	{
		int opt = 0;

		while ((opt = getopt(argc, argv, OPTIONS)) != -1) {
			switch(opt) {
				//supplied files
				case 'i':	ifile_name = strdup(optarg);	break;
				case 'o':	ofile_name = strdup(optarg);	break;
				case 'd':	dfile_name = strdup(optarg);	break;

				//number of threads
				case 't':	threads_n  = atoi(optarg);	break;

				//verbose mode and help
				case 'v':	++verbose;			break;
				case 'h':
						fprintf(stderr, "%s", HELP);
						exit(EXIT_SUCCESS);
						break;

				//apply nice to our process
				case 'n':	nice(NICE_VALUE);		break;
			}
		}
	}

	//valid thread count check
	if (threads_n < 1 || threads_n > 40) {
		fprintf(stderr, "invalid thread count %d\n", threads_n);
		exit(EXIT_FAILURE);
	}

	//dictionary file provided check
	if (dfile_name == NULL) {
		fprintf(stderr, "must give name for dictionary input file with -d\n");
		exit(EXIT_FAILURE);
	}

	//input file provided check
	if (ifile_name == NULL)	{
		fprintf(stderr, "must give name for hashed password input file with -i\n");
		exit(EXIT_FAILURE);
	}

	//input file pointer
	ifile_fp = fopen(ifile_name, "r");
	if (ifile_fp == NULL) {
		fprintf(stderr, "failed to open input file\n");
		exit(EXIT_FAILURE);
	}

	//dictionary file pointer
	dfile_fp = fopen(dfile_name, "r");
	if (ifile_fp == NULL) {
		fprintf(stderr, "failed to open input file\n");
		exit(EXIT_FAILURE);
	}

	//output file pointer
	ofile_fp = (ofile_name) ? fopen(ofile_name, "w") : stdout;
		
	//line counts for input and dictionary
	ifile_l = get_lc(ifile_fp);
	dfile_l = get_lc(dfile_fp);

	//verbose stuff
	if (verbose > 0) {
		fprintf(stderr, "word count: %d\n", ifile_l);
		fprintf(stderr, "word count: %d\n", dfile_l);
	}

	//allocated the space for the passwds and dict_in
	passwds = alloc_a(ifile_l, CRYPT_OUTPUT_SIZE);
	dict_in = alloc_a(dfile_l, CRYPT_MAX_PASSPHRASE_SIZE);

	//initialize the contents of the passwds and dict_in
	init_a(passwds, ifile_l, CRYPT_OUTPUT_SIZE, ifile_fp);
	init_a(dict_in, dfile_l, CRYPT_MAX_PASSPHRASE_SIZE, dfile_fp);

	//initialize memory for threads
	threads = malloc(threads_n * sizeof(pthread_t));

	//start timer for the main program
	gettimeofday(&t0, NULL);

	if (verbose > 1)	fprintf(stderr, "Threads spun up\n");	//verbose message

	//create threads to run decrypt function
	for (tid = 0; tid < threads_n; ++tid) pthread_create (&threads[tid], NULL, decrypt, (void*) tid);
	for (tid = 0; tid < threads_n; ++tid) pthread_join   (threads[tid] , NULL);

	//stop timer for time of day
	gettimeofday(&t1, NULL);

	//print the program stats!
	fprintf(stderr, "total:%4d%9.2f sec", threads_n, elapsed_time(&t0, &t1));
	for (hash_algorithm_t a = DES; a < ALGORITHM_MAX; ++a) {
		fprintf(stderr, "%17s:%6d", algorithm_string[a], alg_c[a]);
	}
	fprintf(stderr, "  total:%9d\n", ifile_l);

	//verbose message
	if (verbose > 1)	fprintf(stderr, "Threads joined\n");

	//free allocated memory
	free_a(passwds, ifile_l);
	free_a(dict_in, dfile_l);
	free(threads);

	//close all files
	fclose(ifile_fp);
	fclose(dfile_fp);
	fclose(ofile_fp);

	return EXIT_SUCCESS;
}

int get_lc(FILE *fp) {
	char buf[BUF_SIZE] = {'\0'};
	int  n             = 0;

	for(;feof(fp) == 0;) {
		size_t res = fread(buf, 1, sizeof(buf), fp);
		if (ferror(fp))	exit(EXIT_FAILURE);
		for (int i = 0; i < (int) res; ++i)
			if (buf[i] == '\n')
				++n;
	}
		
	rewind(fp);
	return n;
}

char **alloc_a(int d1, int d2) {
	char **a = (char **)malloc(d1 * sizeof(char *));

	for (int i = 0; i < d1; ++i)	{
		a[i] = (char *)malloc(d2 * sizeof(char));
	}

	return a;
}

void init_a(char **a, int d1, int d2, FILE *fp) {
	for (int i = 0; i < d1; ++i) {
		fgets(a[i], d2, fp);
		//STOM on the newline
		a[i][strlen(a[i]) - 1] = '\0';
	}

	rewind(fp);
	return;
}

void free_a(char **a, int n) {
	for (int i = 0; i < n; ++i) {
		free(a[i]);
	}

	free(a);
	return;
}

double elapsed_time(struct timeval *t0, struct timeval *t1) {
	double et = (((double) (t1->tv_usec - t0->tv_usec))
			/ MICROSECONDS_PER_SECOND)
		+ ((double) (t1->tv_sec - t0->tv_sec));

	return et;
}

void *decrypt(void *v) {
	struct crypt_data crypt_d;
	struct timeval t0;
	struct timeval t1;
	char   *crypt_return = NULL;
	int    alg_t[8]      = {0};
	int    total_alg     = 0;

	//for (hash_algorithm_t a = 0; a < ALGORITHM_MAX; ++a)	alg_c_i[a] = alg_c[a];

	crypt_d.initialized = 0;
	gettimeofday(&t0, NULL);

	for (int i = get_next_line(); i < ifile_l; i = get_next_line()) {
		if (verbose > 0) {
			fprintf(stderr, "thread%3ld: cracking %s\n", (long) (v), passwds[i]);
		}

		if (passwds[i][0] != '$') {
			++alg_t[DES];
			++alg_c[DES];	//global
		}
		else {
			switch(passwds[i][1]) {
			case '3':
				++alg_t[NT];
				++alg_c[NT];
				break;
			case '1':
				++alg_t[MD5];
				++alg_c[MD5];
				break;
			case '5':
				++alg_t[SHA256];
				++alg_c[SHA256];
				break;
			case '6':
				++alg_t[SHA512];
				++alg_c[SHA512];
				break;
			case 'y':
				++alg_t[YESCRYPT];
				++alg_c[YESCRYPT];
				break;
			case 'g':
				++alg_t[GOST_YESCRYPT];
				++alg_c[GOST_YESCRYPT];
				break;
			case '2':
				++alg_t[BCRYPT];
				++alg_c[BCRYPT];
				break;
			default:
				fprintf(stderr, "unrecognized prefix %c\n", passwds[i][1]);
				exit(EXIT_FAILURE);
			}
		}

		for (int j = 0; j < dfile_l; ++j) {
			strncpy(crypt_d.setting, passwds[i], CRYPT_OUTPUT_SIZE);
			strncpy(crypt_d.input  , dict_in[j], CRYPT_MAX_PASSPHRASE_SIZE);
			crypt_return = crypt_r(dict_in[j], passwds[i], &crypt_d);

			if (strncmp(passwds[i], crypt_return, strlen(passwds[i])) == 0) {
				fprintf(ofile_fp, "cracked  %s  %s\n", dict_in[j], crypt_d.output);
				++total_alg;
				j = dfile_l;	//quit the for loop
			}

			memset(&crypt_return, 0, sizeof(char *));
			memset(&crypt_d     , 0, sizeof(struct crypt_data));
			crypt_d.initialized = 0;
		} // dictionary file for

	} // input (hash) file for
	gettimeofday(&t1, NULL);

	//print hashing stats for this thread
	fprintf(stderr, "thread:%3ld%9.2f sec", (long) (v), elapsed_time(&t0, &t1));
	for (hash_algorithm_t a = DES; a < ALGORITHM_MAX; ++a) {
		fprintf(stderr, "%17s:%6d", algorithm_string[a], alg_t[a]);
	}
	fprintf(stderr, "  total:%9d\n", total_alg);

	pthread_exit(EXIT_SUCCESS);
	//return NULL;
}

int get_next_line(void) {	
	static int line_n               = 0;	// next line
	static     pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
	int        line_c               = 0;	// current line 

	pthread_mutex_lock(&lock);
	line_c = line_n++;
	pthread_mutex_unlock(&lock);

	return line_c;
}
