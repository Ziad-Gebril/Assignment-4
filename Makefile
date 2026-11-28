all:
	g++ producer.cpp -o producer -pthread
	g++ consumer.cpp -o consumer -pthread

clean:
	rm -f producer consumer