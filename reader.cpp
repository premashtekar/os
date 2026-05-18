#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

// Shared resources
pthread_mutex_t rw_mutex;      // Controls access to the shared resource (for writers)
pthread_mutex_t read_count_mutex;  // Protects read_count variable
int read_count = 0;             // Number of readers currently reading
int shared_data = 0;            // Shared data resource

// Thread control
int running = 1;                // Flag to stop threads after simulation

// Random number generator helper
int random_ms(int min, int max) {
    return (rand() % (max - min + 1)) + min;
}

void* reader(void* arg) {
    int id = *(int*)arg;

    while (running) {
        // Entry section for readers
        pthread_mutex_lock(&read_count_mutex);
        read_count++;
        if (read_count == 1) {
            // First reader locks the resource for writers
            pthread_mutex_lock(&rw_mutex);
        }
        pthread_mutex_unlock(&read_count_mutex);

        // Critical section - Reading
        printf("Reader %d is reading. Value = %d\n", id, shared_data);
        fflush(stdout);
        usleep(random_ms(100, 500) * 1000);  // Simulate reading time (microseconds)

        // Exit section for readers
        pthread_mutex_lock(&read_count_mutex);
        read_count--;
        if (read_count == 0) {
            // Last reader unlocks the resource for writers
            pthread_mutex_unlock(&rw_mutex);
        }
        pthread_mutex_unlock(&read_count_mutex);

        // Non-critical section
        usleep(random_ms(100, 500) * 1000);
    }

    return NULL;
}

void* writer(void* arg) {
    int id = *(int*)arg;

    while (running) {
        // Entry section for writers
        pthread_mutex_lock(&rw_mutex);

        // Critical section - Writing
        shared_data++;
        printf("Writer %d is writing. New value = %d\n", id, shared_data);
        fflush(stdout);
        usleep(random_ms(100, 500) * 1000);  // Simulate writing time

        // Exit section for writers
        pthread_mutex_unlock(&rw_mutex);

        // Non-critical section
        usleep(random_ms(200, 1000) * 1000);
    }

    return NULL;
}

int main() {
    const int NUM_READERS = 3;
    const int NUM_WRITERS = 2;

    pthread_t reader_threads[NUM_READERS];
    pthread_t writer_threads[NUM_WRITERS];
    int reader_ids[NUM_READERS];
    int writer_ids[NUM_WRITERS];

    // Initialize random seed
    srand(time(NULL));

    // Initialize mutexes
    pthread_mutex_init(&rw_mutex, NULL);
    pthread_mutex_init(&read_count_mutex, NULL);

    printf("Starting Readers-Writers Problem Simulation (Readers Priority)\n");
    printf("==============================================================\n");
    printf("Note: Multiple readers can read simultaneously, but writers have exclusive access.\n");
    printf("Readers have priority over writers.\n\n");
    fflush(stdout);

    // Create reader threads
    for (int i = 0; i < NUM_READERS; i++) {
        reader_ids[i] = i + 1;
        pthread_create(&reader_threads[i], NULL, reader, &reader_ids[i]);
    }

    // Create writer threads
    for (int i = 0; i < NUM_WRITERS; i++) {
        writer_ids[i] = i + 1;
        pthread_create(&writer_threads[i], NULL, writer, &writer_ids[i]);
    }

    // Let the simulation run for 5 seconds
    sleep(5);

    // Stop all threads
    running = 0;

    // Wait for threads to finish
    for (int i = 0; i < NUM_READERS; i++) {
        pthread_join(reader_threads[i], NULL);
    }
    for (int i = 0; i < NUM_WRITERS; i++) {
        pthread_join(writer_threads[i], NULL);
    }

    printf("\nSimulation finished after 5 seconds.\n");
    fflush(stdout);

    // Destroy mutexes
    pthread_mutex_destroy(&rw_mutex);
    pthread_mutex_destroy(&read_count_mutex);

    return 0;
}
