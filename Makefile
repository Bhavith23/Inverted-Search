a.out: main.o create_DB.o display.o function.o save.o update.o search.o
	gcc -o a.out main.o create_DB.o display.o function.o save.o update.o search.o

main.o: main.c header.h
	gcc -c main.c

create_DB.o: create_DB.c header.h
	gcc -c create_DB.c

display.o: display.c header.h
	gcc -c display.c

function.o: function.c header.h
	gcc -c function.c

save.o: save.c header.h
	gcc -c save.c

update.o: update.c header.h
	gcc -c update.c

search.o: search.c header.h
	gcc -c search.c

clean:
	rm -f *.o a.out
