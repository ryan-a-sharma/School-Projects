// template code provided by rchaney@pdx.edu
// rysharma@pdx.edu
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
// Other include files???
// ... ... ...
#include <pwd.h>
#include <string.h>

// sample command line
// ./whodat -L 3 rchaney dmcgrath

#define OPTIONS "hpPlL:vY"

#define COWSAY "cowsay -W60"
#define CRESET "\033[0m"
#define COLOR  "\033[34;47m"

// I just like having these.
#ifndef FALSE
# define FALSE 0
#endif // FALSE
#ifndef TRUE
# define TRUE 1
#endif // TRUE

#define LOGON_INFO "last | grep %s"
#define LOGON_LINES_DEFAULT 2
#define LOGIN_LINE_LEN 200

#define MAX_LINE_LEN 1024

#define PROJECT ".project"
#define PLAN ".plan"

#define HELP \
	"./whodat [-hpPlL:vY] [logname1] [logname2] ... [lognameN]\n" \
	"\t-l\tDo not show recent logon information\n" \
	"\t-L #\tNumber of recent logon records to show\n" \
	"\t-p\tDo not show .plan\n" \
	"\t-P\tDo not show .project\n" \
	"\t-v\tVerbose mode\n" \
	"\t-h\tShow help text and exit\n" \
	"\t-Y\tYou got this!!!\n" //I got this!!!

int get_user_by_name(const char *);
void print_user_info(const struct passwd *);
void show_logon_info(const char *, const int);

int main(int argc, char *argv[])
{
	int opt = -1;
	
	int show_logon_lines = LOGON_LINES_DEFAULT;
	int show_plan = TRUE;
	int show_project = TRUE;
	int verbose_level = 0;
	char buf[MAX_LINE_LEN] = {'\0'};
	char project_path[LOGIN_LINE_LEN] = {'\0'};
	char plan_path[LOGIN_LINE_LEN] = {'\0'};
	FILE *project_fp = NULL;
	FILE *plan_fp = NULL;

	{
		while ((opt = getopt(argc, argv, OPTIONS)) != -1) {
			switch (opt) {
				case 'l':
					show_logon_lines = FALSE;
					break;
				case 'L':
					if ((sscanf(optarg, "%d", &show_logon_lines) != 1) || (show_logon_lines < 0)) {
						show_logon_lines = LOGON_LINES_DEFAULT;
					}
					break;
				case 'p':
					show_plan = FALSE;
					break;
				case 'P':
					show_project = FALSE;
					break;
				case 'v':
					++verbose_level;
					fprintf(stderr, "verbose enabled %d\n", verbose_level);
					break;
				case 'h':
					printf("%s", HELP);
					exit(EXIT_SUCCESS);
					break;
				case 'Y':
					{
						char cowsay[LOGIN_LINE_LEN] = {'\0'};

						// This is just for fun.
						sprintf(cowsay, COWSAY " \"%s %s %s\"", COLOR, "You got this!!!", CRESET);
						system(cowsay);
						return EXIT_SUCCESS;
					}
					break;
				default: /* '?' */
					// ... ... ...
					fprintf(stderr, "unknown option...  Exiting.\n");
					exit(EXIT_FAILURE);
					break;
			}
		}
	}

	// ... ... ...
	// Iterate through all the logon names on the command line.
	for (int i = optind; i < argc; i++) {
		//verbose mode
		if (verbose_level != 0) {
			fprintf(stderr, ">> Fetching information for user %s <<\n", argv[i]);
		}

		//user info
		if (get_user_by_name(argv[i]) != FALSE) {
			//logon info
			if (show_logon_lines != FALSE) {
				show_logon_info(argv[i], show_logon_lines);
			}
			else if (verbose_level > 0) {
				fprintf(stderr, ">> Logon information not requested for %s <<\n", argv[i]);
			}
			//project
			if (show_project) {
				strcat(project_path, "/u/");
				strcat(project_path, argv[i]);
				strcat(project_path, "/.project");
				printf("Project: ");
					
				project_fp = fopen(project_path, "r");
				if (project_fp == NULL) {
					printf("N/A\n");
				}
				else {
					printf("\n");
					while (fgets(buf, MAX_LINE_LEN, project_fp) != NULL) {
						fputs(buf, stdout);
						if (strchr(buf, '\n') == NULL) {
							printf("\n");	
						}
					}
				}

				memset(project_path, '\0', sizeof(project_path));
			}
			else if (verbose_level > 0) {
				fprintf(stderr, ">> Project information not requested for %s <<\n", argv[i]);
			}
			//plan
			if (show_plan) {
				strcat(plan_path, "/u/");
				strcat(plan_path, argv[i]);
				strcat(plan_path, "/.plan");
				printf("Plan:");
				plan_fp = fopen(plan_path, "r");
				if (plan_fp == NULL) {
					printf(" N/A\n");
				}
				else {
					printf("\n");
					while (fgets(buf, MAX_LINE_LEN, plan_fp) != NULL) {
						fputs(buf, stdout);
						if (strchr(buf, '\n') == NULL) {
							printf("\n");	
						}
					}
				}

				memset(plan_path, 0, sizeof(plan_path));

			}
			else if (verbose_level > 0) {
				fprintf(stderr, ">> Plan information not requested for %s <<\n", argv[i]);
			}
			printf("\n");
		}
		
	}

	return EXIT_SUCCESS;
}


int get_user_by_name(const char *logname)
{
	// This is a function I used. Make any change you want or delete it.
	struct passwd *pwd;
	if ((pwd = getpwnam(logname)) == NULL) {
		fprintf(stderr, "User entry not found for logname = %s\n\n", logname);
		return FALSE;
	}

	else {
		print_user_info(pwd);
		return TRUE;
	}
}

void print_user_info(const struct passwd *pwd)
{
	// This is a function I used. Make any change you want or delete it.
	printf("Logname: %s\n\tName:  %s\n\tUID:   %d\n\tGID:   %d\n\tHome:  %s\n\tShell: %s\n",
			pwd->pw_name, pwd->pw_gecos, pwd->pw_uid, pwd->pw_gid, pwd->pw_dir, pwd->pw_shell);


}

// Since the use of popen()/pclose() are kind of far in our future, I'm
// providing this code. It sure makes doing this part easy.
void show_logon_info(const char *logname, const int show_logon_lines)
{
	char cmd[LOGIN_LINE_LEN] = {'\0'};
	char logon[LOGIN_LINE_LEN] = {'\0'};
	FILE *logon_info = NULL;
	int logon_count = 0;

	if (getpwnam(logname) == NULL) {
		return;
	}

	fprintf(stdout, "Recent logon information:\n");
	sprintf(cmd, LOGON_INFO, logname);
	logon_info = popen(cmd, "r");
	if (logon_info != NULL) {
		for (int i = 0; i < show_logon_lines; ++i) {
			if (fgets(logon, LOGIN_LINE_LEN, logon_info) == NULL) {
				break;
			}
			fputs(logon, stdout);
			++logon_count;
		}
		pclose(logon_info);
		if (logon_count == 0) {
			fprintf(stdout, "** No recent logon information. **\n");
		}
	}
	else {
		perror("could not popen() connection");
	}
}
