#include<stdio.h>
#include<unistd.h>
#include<pthread.h>
#include<time.h>

typedef int (*CompareFn)(void**, void**);

pthread_mutex_t lock1, lock2;

void lock_in_order(pthread_mutex_t* l1, pthread_mutex_t* l2) {
	pthread_mutex_lock(l1);
	pthread_mutex_lock(l2);
}

void unlock_in_order(pthread_mutex_t* l1, pthread_mutex_t* l2) {
	pthread_mutex_unlock(l2);
	pthread_mutex_unlock(l1);
}

int compare_mutexes(void** l1, void** l2) {
	pthread_mutex_t *lock1 = (pthread_mutex_t *) *l1; 
	pthread_mutex_t *lock2 = (pthread_mutex_t *) *l2; 
	return lock1 < lock2;
}

void swap(pthread_mutex_t** l1, pthread_mutex_t** l2, CompareFn fn) {
	if (fn((void**)l1,(void**) l2)) {
		pthread_mutex_t *tmp = *l1;
		*l1 = *l2;
		*l2 = tmp;	
	}
}

void* threadA(void* arg) {
	pthread_mutex_t *first = &lock1, *second = &lock2;
	swap(&first, &second, compare_mutexes);

	printf("Thread A acquires both lock\n");
	lock_in_order(first, second);
	sleep(1);	
	unlock_in_order(first, second);
	printf("Thread A unlock both threads\n");
}

void* threadB(void* arg) {
	pthread_mutex_t *first = &lock1, *second = &lock2;
	swap(&first, &second, compare_mutexes);

	printf("Thread B acquires both lock\n");
	lock_in_order(first, second);
	sleep(1);	
	unlock_in_order(first, second);
	printf("Thread B unlock both locks\n");
}

int main() {
	pthread_t t1, t2;
	pthread_mutex_init(&lock1, NULL);	
	pthread_mutex_init(&lock2, NULL);	

	pthread_create(&t1, NULL, threadA, NULL);
	pthread_create(&t2, NULL, threadB, NULL);

	pthread_join(t1, NULL);
	pthread_join(t2, NULL);

	pthread_mutex_destroy(&lock1);	
	pthread_mutex_destroy(&lock2);	

	printf("All threads are done");
	return 0;
}
