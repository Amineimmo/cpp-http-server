# HTTP Server from scratch using C++
C++ HTTP Server — Development Roadmap

A lightweight HTTP/1.1 server built from scratch in C++20 using Linux POSIX sockets, without networking frameworks or third-party HTTP libraries.

Level 1 — Core Requirements: Functional HTTP Server

* [done]	Create TCP sockets using POSIX sockets
* [done]	Bind to an IP address and port
* [done]	Listen for incoming connections
* [done]	Accept client connections
* [done]	Parse HTTP/1.1 requests
* [ ]	Support GET, POST and HEAD methods
* [ ]	Generate HTTP responses with correct status codes
* [ ]	Support HTTP headers and Content-Length
* [ ]	Handle HTTP request bodies
* [ ]	Serve static files (HTML, CSS, JavaScript, images)
* [ ]	Implement basic routing (/, /about, /api/users)

Level 2 — Engineering Requirements: Reliability & Concurrency

* [ ]	Support multiple simultaneous clients using threads
* [ ]	Handle malformed HTTP requests safely
* [ ]	Implement configurable connection timeouts
* [ ]	Prevent directory traversal attacks (../)
* [ ]	Implement resource management using RAII
* [ ]	Handle client disconnections gracefully
* [ ]	Implement unit tests
* [ ]	Implement integration tests

Level 3 — Advanced Features: Production-Oriented Engineering

* [ ]	Implement a thread pool
* [ ]	Support HTTP Keep-Alive connections
* [ ]	Implement persistent HTTP connections
* [ ]	Build a structured logging system
* [ ]	Support external configuration files
* [ ]	Benchmark concurrent requests
* [ ]	Implement graceful server shutdown

⸻

Definition of Done — Version 1.0

The project is considered complete when:

* [ ]	Implements HTTP/1.1 request/response fundamentals
* [ ]	Serves static files correctly
* [ ]	Supports GET, POST and HEAD
* [ ]	Provides a functional routing system
* [ ]	Handles concurrent clients through a thread pool
* [ ]	Passes automated tests
* [ ]	Handles malformed requests and client disconnections
* [ ]	Includes complete documentation and architecture explanations

Technical Constraints

Component	Technology
Language	C++20
Operating System	Linux
Networking	POSIX sockets
Build System	Make
Dependencies	C++ Standard Library
Protocol	HTTP/1.1
Concurrency	std::thread / Thread Pool
