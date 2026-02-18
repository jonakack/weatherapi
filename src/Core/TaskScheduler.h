// ============================================================================
// TaskScheduler.h
// ============================================================================
//
// Instance-based task scheduler with dynamic allocation and prioritization.
// Tasks are organized by priority level for efficient execution.
//
// Features:
// - Four priority levels (LOW, NORMAL, HIGH, CRITICAL)
// - Deferred task destruction to avoid iterator invalidation
// - Monotonic time-based callbacks for consistent timing
//
// ============================================================================

#ifndef __TaskScheduler_h_
#define __TaskScheduler_h_

#include <stdint.h>
#include "LinkedList.h"

// Task priority levels - higher values execute first
typedef enum
{
	TASK_PRIORITY_LOW = 0,
	TASK_PRIORITY_NORMAL = 1,
	TASK_PRIORITY_HIGH = 2,
	TASK_PRIORITY_CRITICAL = 3,
	TASK_PRIORITY_COUNT = 4 // Number of priority levels
} TaskPriority;

// Task structure representing a single scheduled task
typedef struct
{
	void *context;
	void (*callback)(void *context, uint64_t monTime);
	TaskPriority priority;
	int destroy; // Flag: 1 if task should be destroyed after current work cycle
} Task;

// Instance-based task scheduler with dynamic allocation and prioritization
// Tasks are organized by priority level for efficient execution
typedef struct
{
	LinkedList *priorityQueues[TASK_PRIORITY_COUNT]; // One queue per priority level
	size_t totalTasks; // Total number of tasks across all priorities
} TaskScheduler;

// Initiate a new task scheduler instance
//
// Returns: Pointer to new TaskScheduler, or NULL on allocation failure
TaskScheduler *TaskScheduler_Initiate();

// Dispose of a task scheduler instance and all its tasks
//
// Double pointer is used to prevent dangling pointers.
//
// Params:
//   _Scheduler - Pointer to scheduler pointer (will be set to NULL)
void TaskScheduler_Dispose(TaskScheduler **_Scheduler);

// Initiate a new task with specified priority
//
// Params:
//   _Scheduler - Scheduler instance
//   _Context   - User context passed to callback
//   _Callback  - Function to call when task executes
//   _Priority  - Priority level for the task
// Returns: Pointer to initiated task, or NULL if allocation fails
Task *TaskScheduler_InitiateTask(TaskScheduler *_Scheduler, void *_Context, void (*_Callback)(void *_Context, uint64_t _MonTime), TaskPriority _Priority);

// Destroy a task and remove it from scheduler
//
// Marks task for destruction. Actual removal happens during next
// TaskScheduler_Work() call to avoid iterator invalidation.
//
// Params:
//   _Scheduler - Scheduler instance
//   _Task      - Task to destroy
void TaskScheduler_DestroyTask(TaskScheduler *_Scheduler, Task *_Task);

// Execute all scheduled tasks in priority order (highest first)
//
// Params:
//   _Scheduler - Scheduler instance
//   _MonTime   - Monotonic timestamp passed to task callbacks
void TaskScheduler_Work(TaskScheduler *_Scheduler, uint64_t _MonTime);

// Get total number of tasks across all priority levels
//
// Params:
//   _Scheduler - Scheduler instance
// Returns: Total task count
int TaskScheduler_GetTaskCount(TaskScheduler *_Scheduler);

// Get number of tasks at specific priority level
//
// Params:
//   _Scheduler - Scheduler instance
//   _Priority  - Priority level to query
// Returns: Task count for that priority
int TaskScheduler_GetTaskCountByPriority(TaskScheduler *_Scheduler, TaskPriority _Priority);

#endif //__TaskScheduler_h_
