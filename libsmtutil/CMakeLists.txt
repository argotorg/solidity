set(sources
	CHCSmtLib2Interface.cpp
	CHCSmtLib2Interface.h
	Exceptions.h
	SMTLib2Commands.cpp
	SMTLib2Commands.h
	SMTLib2Context.cpp
	SMTLib2Context.h
	SMTLib2Parser.cpp
	SMTLib2Parser.h
	SolverInterface.h
	Sorts.cpp
	Sorts.h
	Helpers.h
)


add_library(smtutil ${sources})
target_link_libraries(smtutil PUBLIC solutil Boost::boost)
