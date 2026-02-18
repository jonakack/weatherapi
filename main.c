#include <stdio.h>
#include <signal.h>
#include "TaskScheduler.h"
#include "Utils.h"
#include "WeatherServer.h"

// Global flag for shutdown the server using signal.h
static volatile int running = 1;

void signal_handler(int signum)
{
	if (signum == SIGINT) {
		printf("\nSIGINT received. Forecast: 100%% chance of shutdown.\n");
		running = 0;
	}
}

int main()
{
	// Set up signal handler for shutdown
	signal(SIGINT, signal_handler);

	TaskScheduler* scheduler = TaskScheduler_Initiate();
	if(scheduler == NULL)
	{
		return -1; 
	}

	WeatherServer server;
	WeatherServer_Initiate(&server, scheduler);

	while(running)
	{
		TaskScheduler_Work(scheduler, SystemMonotonicMS());
		usleep(1000); // Sleep for 1 ms to prevent busy-waiting
	}

	WeatherServer_Dispose(&server);

	TaskScheduler_Dispose(&scheduler);

	return 0;
}