//  rchaney@pdx.edu
// rysharma@pdx.edu

// Ryan Sharma
// Kayla Tran
// Hector Ojeda

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/inotify.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>
#include <sys/stat.h>

// Max number of events to read in a single gulp, or at least try...
#define MAX_EVENTS 1024

// Assume that the length of the filename won't exceed 100
// characters. This is not the limitation that it sounds.
// It is really just the basename of the file.
#define LEN_NAME 100

// size of one event
#define EVENT_SIZE  (sizeof(struct inotify_event))

// buffer to store the data of events
#define BUF_LEN (MAX_EVENTS * (EVENT_SIZE + LEN_NAME))

// I make these (module) global so that I can close them in the
// exit handler.

static int fd = -1;
static int wd = -1;

static unsigned data_count_lines = 0;
static unsigned data_count_files = 0;
static unsigned total_events = 0;      // not really used anymore :-(*/
static char dir_to_monitor[LEN_NAME] = {0}; // you'll sprintf() into this
					    // you'll need this is a couple places

static void sigint_handler(int sig);  // for handling SIGINT
static void remove_notify( void );    // an exit handler
static void process_csv_file(char *); // to "processe" all those files
static void show_stats(int);          // for SIGUSR1 and SIGUSR2

int main(void)
{
	int length;
	int event_index = 0;
	int event_count = 0;
	int result = 0;
	char buffer[BUF_LEN] = {0};

	// sprintf() into dir_to_monitor, think about getenv("HOME")
	sprintf(dir_to_monitor, "%s/cs333/Labs/Lab4/Lab4_J", getenv("HOME"));
	result = mkdir(dir_to_monitor, S_IRWXU | S_IRWXG | S_IROTH | S_IXOTH);

	// call mkdir() with above directory
	// if mkdir() returns 0, it was a sussess
	if 	(result == 0)
		fprintf(stderr, "Directory %s created\n", dir_to_monitor);

	// if mkdir() returns non-zero, errno == EEXIST mean it already exists
	else if (errno == EEXIST)
		fprintf(stderr, "Directory %s exists\n" , dir_to_monitor);

	// otherwise, FAILURE and exit
	else
		exit(EXIT_FAILURE);


	// extablish handlers
	// exit handler (atexit())
	atexit(remove_notify);

	// signal handlers
	(void) signal(SIGINT , sigint_handler);
	(void) signal(SIGUSR1, show_stats);
	(void) signal(SIGUSR2, show_stats);

	// the simulator needs this. that means you need it too.
	fprintf(stderr, "Data watcher begun: pid = %d\n", getpid());

	// Initialize inotify() system. We have to do this before we can use
	// the inotify interface. think fd = inotify_init()
	fd = inotify_init();

	// You can get a complete list of all the possible events and their
	// meaning by doing 'man 7 inotify'.
	// add watchers for the events we care about (IN_CLOSE_WRITE | IN_MOVED_TO)
	wd = inotify_add_watch(fd, dir_to_monitor, IN_CLOSE_WRITE | IN_MOVED_TO);

	// Loop until a control-C is pressed.
	for ( ; ; ) {
		// Read from the file descriptor we created to watch the directory.
		length = read(fd, buffer, BUF_LEN);
		event_count = 0;
		total_events ++;

		if (length < 0) {
			// barf
			perror("read error on the event notifier fd");
			exit(EXIT_FAILURE);
		}
		if (0 == length) {
			printf("zero length event list read\n");
			continue;
		}
		event_index = 0;
		while (event_index < length) {
			// Pull out an event from the list of returned events.
			// sort of a gnarly cast/address of/index
			struct inotify_event *event = (struct inotify_event *) &buffer[event_index];

			++event_count;
			if (event->len > 0) {
				// Make sure we have an event with some content we care about.
				// this is where you check the event->mask for events we care about
				//     IN_CLOSE_WRITE and IN_MOVED_TO. You have to check for both in an ||
				if ((event->mask & IN_CLOSE_WRITE) || (event->mask & IN_MOVED_TO)) {
					// check to see if this is a csv file
					char *ext = strrchr(event->name, '.');
					if (ext) {
						// if so, process it
						if (strcasecmp(ext, ".bash") == 0) {
							process_csv_file(event->name);
						}
					}
				}
				else {
					// Hmmmmm...  We received a event that we are not managing correctly.
					printf( "  Some other event occured on %s\n", event->name);
				}

				// Skip ahead to the next event in the list.
				event_index += EVENT_SIZE + event->len;
			}
			else {
				// This is an event with a length == 0.
				// wierd...
				break;
			}
		}
	}
	return EXIT_SUCCESS;
}


static void process_csv_file(char *file_name)
{
	int  lines_init         = data_count_lines;
	FILE *fp                = NULL;
	char buf[BUF_LEN]       = {'\0'};
	char file_path[BUF_LEN] = {'\0'};

	sprintf(file_path, "%s/%s", dir_to_monitor, file_name);

	fp = fopen(file_path, "r");
	++data_count_files;

	if (fp) {
		while (fgets(buf, sizeof(buf), fp)) {
			++data_count_lines;
		}

		fprintf(stderr, "\tFile %s processed: records = %d\n", file_name, (data_count_lines - lines_init));
		fclose(fp);
	}
}

// a SIGINT handler. How handy is that?
static void sigint_handler(__attribute__((unused)) int sig)
{
	// Terminate program.
	raise(SIGUSR1);

	// The atexit() function will handle closing stuff.
	exit(EXIT_SUCCESS);
}

// the exit handler
static void remove_notify( void )
{
	// Clean up.
	fprintf(stderr, "\n*** Cleaning up the inotify structures ***\n");

	if ((fd > 0) && (wd > 0)) {
		// remove watches
		inotify_rm_watch(fd, wd);

		// close fd
		close(fd);
	}
}

static void show_stats(int sig)
{
	switch (sig) {
		case SIGUSR1:
			fprintf(stdout, "Files processed   : %d\n", data_count_files);
			fprintf(stdout, "Records processed : %d\n", data_count_lines);
			break;
		case SIGUSR2:
			fprintf(stdout, "Files processed   : %d\n", data_count_files);
			fprintf(stdout, "Records processed : %d\n", data_count_lines);
			fprintf(stdout, "*** Resetting file stats ***\n");
			data_count_files = data_count_lines = 0;
			break;
		default:
			fprintf(stderr, "Unknown signal delivered %u\n", sig);
			break;
	}
}
