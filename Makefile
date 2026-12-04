parking_app: src/main.cpp
	g++ -std=c++17 -Iinclude src/main.cpp -o parking_app

run: parking_app
	./parking_app

clean:
	rm -f parking_app
