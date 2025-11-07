build:
	gcc main.c -o main -lpthread
run: build
	./main
clean:
	rm -rf *.o main
