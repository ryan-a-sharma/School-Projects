// rysharma@pdx.edu

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <sys/stat.h>
#include <zlib.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>

#include "viktar.h"

#define HELP \
	"help text\n" \
	"\t./viktar\n" \
	"\tOptions: xctTf:Vhv\n" \
	"\t\t-x\t\textract file/files from archive\n" \
	"\t\t-c\t\tcreate an archive file\n" \
	"\t\t-t\t\tdisplay a short table of contents of the archive file\n" \
	"\t\t-T\t\tdisplay a long table of contents of the archive file\n" \
	"\t\tOnly one of xctTV can be specified\n" \
	"\t\t-f filename\tuse filename as the archive file\n" \
	"\t\t-V\t\tvalidate the crc values in the viktar file\n" \
	"\t\t-v\t\tgive verbose diagnostic messages\n" \
	"\t\t-h\t\tdisplay this AMAZING help message\n"


void toc_short(int iarch, char *filename);
void toc_long(int iarch, char *filename);
void create(int iarch, char *archive_member);
void extract(int iarch, char *filename, char *archive_member);
void validate(int iarch, char *filename);

char *strmode(mode_t mode);


int
main(int argc, char *argv[]) {

	int opt = -1;
	int verbose_level = FALSE;
	char *filename = NULL;
	char *archive_member = NULL;
	int iarch = STDIN_FILENO;
	viktar_action_t action = ACTION_NONE;

	{
		while ((opt = getopt(argc, argv, OPTIONS)) != -1) {
			switch(opt) {
			case 'x': action = ACTION_EXTRACT;      break;
			case 'c': action = ACTION_CREATE;       break;
			case 't': action = ACTION_TOC_SHORT;    break;
			case 'T': action = ACTION_TOC_LONG;     break;
			case 'V': action = ACTION_VALIDATE;     break;

			case 'f': filename = optarg;            break;
			case 'h':
				fprintf(stderr, "%s", HELP);
				exit(EXIT_SUCCESS);
				break;
			case 'v':
				++verbose_level;
				fprintf(stderr, "verbose level: %d\n", verbose_level);
				break;
			default:
				fprintf(stderr, "oopsie - unrecognized command line option \"%s\"\n", optarg);
				break;

			} // getopt switch
		} // getopt while
	} // getopt scope

	switch (action) {
	case ACTION_NONE:
		fprintf(stderr, "no action supplied\n");
		fprintf(stderr, "exiting without doing ANYTHING...\n");
		exit(EXIT_FAILURE);
		break;

	case ACTION_EXTRACT:
		if (filename != NULL)
			iarch = open(filename, O_RDONLY);

		if (optind == argc)
			extract(iarch, filename, archive_member);

		else {
			for (int i = optind; i < argc; ++i) {
				archive_member = malloc(VIKTAR_MAX_FILE_NAME_LEN * sizeof(char));
				memset(archive_member, 0, VIKTAR_MAX_FILE_NAME_LEN * sizeof(char));
				strncpy(archive_member, argv[i], VIKTAR_MAX_FILE_NAME_LEN);

				extract(iarch, filename, archive_member);

				free(archive_member);
			}
		}
		close(iarch);
		break;

	case ACTION_CREATE:
		iarch = (filename != NULL) ? open(filename, O_WRONLY | O_CREAT | O_TRUNC) : STDOUT_FILENO;
		fchmod(iarch, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
		write(iarch, VIKTAR_TAG, strlen(VIKTAR_TAG));
		for (int i = optind; i < argc; ++i) {
			archive_member = malloc(strlen(argv[i]) * sizeof(char));
			memset(archive_member, 0, strlen(argv[i]) * sizeof(char));
			strncpy(archive_member, argv[i], strlen(argv[i]));

			create(iarch, archive_member);

			free(archive_member);
		}
		close(iarch);
		break;

	case ACTION_TOC_SHORT:
		if (filename != NULL)
			iarch = open(filename, O_RDONLY);

		toc_short(iarch, filename);

		if (filename != NULL)
			close(iarch);
		break;

	case ACTION_TOC_LONG:
		if (filename != NULL)
			iarch = open(filename, O_RDONLY);

		toc_long(iarch, filename);

		if (filename != NULL)
			close(iarch);
		break;

	case ACTION_VALIDATE:
		if (filename != NULL)
			iarch = open(filename, O_RDONLY);

		validate(iarch, filename);

		if (filename != NULL)
			close(iarch);
		break;

	default:
		fprintf(stderr, "hopefully this message will never print\n");
		exit(EXIT_FAILURE);
		break;
	}


	return EXIT_SUCCESS;

} // main


void toc_short(int iarch, char *filename) {
	viktar_header_t md;
	char            buf[100] = {'\0'};

	(iarch != STDIN_FILENO) ? fprintf(stderr, "reading archive file: \"%s\"\n", filename) 
		: fprintf(stderr, "reading archive from stdin\n");

	if (iarch == -1) {
		fprintf(stderr, "failed to open input archive file \"%s\"\n", filename);
		fprintf(stderr, "exiting...\n");
		exit(EXIT_FAILURE);
	} // if file exists?

	memset(&md, 0, sizeof(viktar_header_t));
	read(iarch, buf, strlen(VIKTAR_TAG));
	if (strncmp(buf, VIKTAR_TAG, strlen(VIKTAR_TAG)) != 0) {
		fprintf(stderr, "not a viktar file: \"%s\"\n"
				, (iarch != STDIN_FILENO) ? filename : "stdin");
		exit(EXIT_FAILURE);
	} // if viktar tag?

	printf("Contents of viktar file: \"%s\"\n"
			, filename != NULL ? filename : "stdin");

	while (read(iarch, &md, sizeof(viktar_header_t)) > 0) {
		printf("\tfile name: %s\n", md.viktar_name);
		lseek(iarch, md.st_size + sizeof(viktar_footer_t)
				, SEEK_CUR);
	} // while read archive members
	return;
} // toc_short


void toc_long(int iarch, char *filename) {	
	viktar_header_t md;
	viktar_footer_t crcs;
	char            buf[100]  = {'\0'};
	char            mtim[100] = {'\0'};
	char            atim[100] = {'\0'};
	char            *mode     = {'\0'};

	(iarch != STDIN_FILENO) ? fprintf(stderr, "reading archive file: \"%s\"\n", filename) 
		: fprintf(stderr, "reading archive from stdin\n");

	if (iarch == -1) {
		fprintf(stderr, "failed to open input archive file \"%s\"\n", filename);
		fprintf(stderr, "exiting...\n");
		exit(EXIT_FAILURE);
	} // if file exists?

	read(iarch, buf, strlen(VIKTAR_TAG));
	if (strncmp(buf, VIKTAR_TAG, strlen(VIKTAR_TAG)) != 0) {
		fprintf(stderr, "not a viktar file: \"%s\"\n"
				, (iarch != STDIN_FILENO) ? filename : "stdin");
		exit(EXIT_FAILURE);
	} // if viktar tag?

	printf("Contents of viktar file: \"%s\"\n"
			, filename != NULL ? filename : "stdin");

	memset(&md  , 0, sizeof(viktar_header_t));
	memset(&crcs, 0, sizeof(viktar_footer_t));

	while (read(iarch, &md, sizeof(viktar_header_t)) > 0) {
		memset(buf, 0, 100);
		memset(mtim, 0, 100);
		memset(atim, 0, 100);

		strftime(mtim, sizeof(mtim), "%Y-%m-%d %H:%M:%S %Z", localtime(&md.st_mtim.tv_sec));
		strftime(atim, sizeof(atim), "%Y-%m-%d %H:%M:%S %Z", localtime(&md.st_atim.tv_sec));
		mode = strmode(md.st_mode);

		printf("\tfile name: %s\n"      , md.viktar_name);
		printf("\t\tmode:         %s\n" , mode);
		printf("\t\tuser:         %s\n" , getpwuid(md.st_uid)->pw_name);
		printf("\t\tgroup:        %s\n" , getgrgid(md.st_gid)->gr_name);
		printf("\t\tsize:         %ld\n", md.st_size);
		printf("\t\tmtime:        %s\n" , mtim);
		printf("\t\tatime:        %s\n" , atim);

		lseek(iarch, md.st_size, SEEK_CUR);

		read(iarch, &crcs, sizeof(viktar_footer_t));

		printf("\t\tcrc32 header: 0x%08x\n", crcs.crc32_header);
		printf("\t\tcrc32 data:   0x%08x\n", crcs.crc32_data);

		memset(&md  , 0, sizeof(viktar_header_t));
		memset(&crcs, 0, sizeof(viktar_footer_t));
		free(mode);
	} // while read archive members

	return;
} // toc_long


void create(int iarch, char *archive_member) {
	unsigned char   buf[100] = {'\0'};
	int             member_fd;
	struct          stat sb;
	viktar_header_t md;
	viktar_footer_t crcs;
	ssize_t len = 0;

	memset(buf  , 0, 100);
	memset(&md  , 0, sizeof(viktar_header_t));
	memset(&crcs, 0, sizeof(viktar_footer_t));

	if (stat(archive_member, &sb) == -1) {
		fprintf(stderr, "failed to stat file: \"%s\"\n", archive_member);
		fprintf(stderr, "exiting...\n");
		exit(EXIT_FAILURE);
	} // if file found

	strncpy(md.viktar_name, archive_member, VIKTAR_MAX_FILE_NAME_LEN);
	md.st_size = sb.st_size;
	md.st_mode = sb.st_mode;
	md.st_uid  = sb.st_uid;
	md.st_gid  = sb.st_gid;
	md.st_atim = sb.st_atim;
	md.st_mtim = sb.st_mtim;

	write(iarch, &md, sizeof(md));

	crcs.crc32_header = crc32(0x0, Z_NULL, 0);	
	crcs.crc32_data   = crc32(0x0, Z_NULL, 0);

	crcs.crc32_header = crc32(crcs.crc32_header, (unsigned char *)&md, sizeof(viktar_header_t));

	member_fd = open(archive_member, O_RDONLY);
	while ((len = read(member_fd, buf, 100)) > 0) {
		crcs.crc32_data = crc32(crcs.crc32_data, buf, len);
		write(iarch, buf, len);
	}

	write(iarch, &crcs, sizeof(viktar_footer_t));

	close(member_fd);

	return;
}

void extract(int iarch, char *filename, char *archive_member) {
	char            *buf      = NULL;
	unsigned char   *data     = NULL;
	ssize_t         len       = 0;
	struct timespec times[2]  = {'\0'};
	int             member_fd = 0;
	viktar_header_t md;
	viktar_footer_t old_crcs;
	viktar_footer_t new_crcs;

	buf = malloc(strlen(VIKTAR_TAG) * sizeof(char));
	memset(&md      , 0, sizeof(viktar_header_t));
	memset(&old_crcs, 0, sizeof(viktar_footer_t));
	memset(&new_crcs, 0, sizeof(viktar_footer_t));

	if (iarch == STDIN_FILENO)
		fprintf(stderr, "reading archive from stdin\n");

	read(iarch, buf, strlen(VIKTAR_TAG));
	if (strncmp(VIKTAR_TAG, buf, strlen(VIKTAR_TAG)) != 0) {
		fprintf(stderr, "not a viktar file: \"%s\"\n"
				, (iarch != STDIN_FILENO) ? filename : "stdin");
		exit(EXIT_FAILURE);
	}


	while (read(iarch, &md, sizeof(viktar_header_t)) > 0) {
		data = malloc(md.st_size);
		memset(data, 0, md.st_size);

		len      = read(iarch, data, md.st_size);
		times[0] = md.st_atim;
		times[1] = md.st_mtim;

		read(iarch, &old_crcs, sizeof(viktar_footer_t));

		//if an archive member is specified and current member does not match, return
		if (archive_member != NULL && (strncmp(archive_member, md.viktar_name, sizeof(md.viktar_name)) != 0))
			return;

		member_fd = open(md.viktar_name, O_WRONLY | O_CREAT | O_TRUNC);

		new_crcs.crc32_header = crc32(0x0, Z_NULL, 0);
		new_crcs.crc32_header = crc32(new_crcs.crc32_header, (unsigned char *)&md, sizeof(viktar_header_t));

		new_crcs.crc32_data = crc32(0x0, Z_NULL, 0);
		new_crcs.crc32_data = crc32(new_crcs.crc32_data, data, md.st_size);

		if (old_crcs.crc32_header != new_crcs.crc32_header) {
			fprintf(stderr, "*** CRC32 failure header: %s  in file: 0x%08x  extract: 0x%08x ***\n"
					, md.viktar_name, old_crcs.crc32_header, new_crcs.crc32_header);
		}

		if (old_crcs.crc32_data != new_crcs.crc32_data) {
			fprintf(stderr, "*** CRC32 failure data: %s  in file: 0x%08x  extract: 0x%08x ***\n"
					, md.viktar_name, old_crcs.crc32_data, new_crcs.crc32_data);
		}

		write(member_fd, data, len);
		fchmod(member_fd, md.st_mode);
		futimens(member_fd, times);

		memset(&md      , 0, sizeof(viktar_header_t));
		memset(&old_crcs, 0, sizeof(viktar_footer_t));
		memset(&new_crcs, 0, sizeof(viktar_footer_t));

		close(member_fd);
		free(data);
	} // while read archive members

	free(buf);
	return;
} //extract

void validate(int iarch, char *filename) {
	char            *buf          = {'\0'};
	unsigned char   *data         = NULL;
	int             member_number = 0;
	viktar_header_t md;
	viktar_footer_t old_crcs;
	viktar_footer_t new_crcs;

	buf = malloc(strlen(VIKTAR_TAG) * sizeof(char));

	if (iarch == STDIN_FILENO)
		fprintf(stderr, "reading archive from stdin\n");

	read(iarch, buf, strlen(VIKTAR_TAG));
	if (strncmp(buf, VIKTAR_TAG, strlen(VIKTAR_TAG)) != 0) {
		fprintf(stderr, "not a viktar file: \"%s\"\n"
				, (iarch != STDIN_FILENO) ? filename : "stdin");
		exit(EXIT_FAILURE);
	} // if viktar tag?

	while (read(iarch, &md, sizeof(viktar_header_t)) > 0) {
		++member_number;
		data = malloc(md.st_size);
		memset(data, 0, md.st_size);

		read(iarch, data, md.st_size);
		read(iarch, &old_crcs, sizeof(viktar_footer_t));

		new_crcs.crc32_header = crc32(0x0, Z_NULL, 0);
		new_crcs.crc32_header = crc32(new_crcs.crc32_header, (unsigned char *)&md, sizeof(viktar_header_t));

		new_crcs.crc32_data = crc32(0x0, Z_NULL, 0);
		new_crcs.crc32_data = crc32(new_crcs.crc32_data, data, md.st_size);

		printf("Validation for data member %d:\n", member_number);

		if (old_crcs.crc32_header == new_crcs.crc32_header) {
			printf("\tHeader crc does match:     0x%08x   0x%08x for member %s\n"
					, new_crcs.crc32_header, old_crcs.crc32_header, md.viktar_name);
		}
		else {
			printf("\tHeader crc does not match: 0x%08x   0x%08x for member %d\n"
					, new_crcs.crc32_header, old_crcs.crc32_header, member_number);
		}

		if (old_crcs.crc32_data == new_crcs.crc32_data) {
			printf("\tData crc does match:       0x%08x   0x%08x for member %s\n"
					, new_crcs.crc32_data, old_crcs.crc32_data, md.viktar_name);
		}
		else {
			printf("\tData crc does not match:   0x%08x   0x%08x for member %d\n"
					, new_crcs.crc32_data, old_crcs.crc32_data, member_number);
		}

		if (old_crcs.crc32_header == new_crcs.crc32_header && old_crcs.crc32_data == new_crcs.crc32_data)
			printf("\tValidation success:        %s for member %d\n", filename, member_number);

		free(data);
	} // while read archive members

	free(buf);
	return;
}

char *strmode(mode_t mode) {
	char *mode_string = malloc(11 * sizeof(char));
	strcpy(mode_string, "----------");

	switch (mode & S_IFMT) {
		case S_IFSOCK: mode_string[0] = 's';	break;
		case S_IFLNK:  mode_string[0] = 'l';	break;
		case S_IFBLK:  mode_string[0] = 'b';	break;
		case S_IFDIR:  mode_string[0] = 'd';	break;
		case S_IFCHR:  mode_string[0] = 'c';	break;
		case S_IFIFO:  mode_string[0] = 'p';	break;
	} // case file type

	if (mode & S_IRUSR) mode_string[1] = 'r';
	if (mode & S_IWUSR) mode_string[2] = 'w';
	if (mode & S_IXUSR) mode_string[3] = 'x';

	if (mode & S_IRGRP) mode_string[4] = 'r';
	if (mode & S_IWGRP) mode_string[5] = 'w';
	if (mode & S_IXGRP) mode_string[6] = 'x';

	if (mode & S_IROTH) mode_string[7] = 'r';
	if (mode & S_IWOTH) mode_string[8] = 'w';
	if (mode & S_IXOTH) mode_string[9] = 'x';

	return mode_string;
}
