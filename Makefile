
ecampus.cgi: src/main.o
	${CXX} -o ecampus.cgi src/main.o -lsqlite3 

clean:
	rm -rf src/main.o ecampus

