dict2: main.o record.o linklist.o bit.o search_output.o ptree.o
	gcc -Wall -g -o dict2 main.o record.o linklist.o bit.o search_output.o ptree.o

main.o: main.c linklist.h search_output.h linklist.h ptree.h
	gcc -c main.c

bit.o: bit.h bit.c
	gcc -c bit.c

record.o: record.c record.h bit.h
	gcc -c record.c

linklist.o: linklist.c linklist.h record.h search_output.h
	gcc -c linklist.c

search_output.o: search_output.c record.h linklist.h
	gcc -c search_output.c

ptree.o: ptree.c ptree.h record.h search_output.h bit.h
	gcc -c ptree.c

clean:
	rm -f -i *.o dict2

