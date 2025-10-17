cmake_minimum_required(VERSION 3.14)

# version will match github releases
project(meowgorithms
	VERSION 0.1.0
	LANGUAGES C
	DESCRIPTION "meowFlute's algorithm library"
)

# C standard and extensions
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)  # Disable compiler-specific extensions

# ============================================================================
# Comprehensive Compiler Warning Configuration for Cross-Platform C Projects
# Supports: GCC, Clang, MSVC, MinGW
# ============================================================================

cmake_minimum_required(VERSION 3.14)

# Function to add compiler warnings to a target
function(target_set_warnings TARGET_NAME)
    set(MSVC_WARNINGS
        /W4                     # Baseline reasonable warnings
        /WX                     # Treat warnings as errors (optional, enable if desired)

        # Enable additional warnings
        /w14242                 # 'identifier': conversion from 'type1' to 'type2', possible loss of data
        /w14254                 # 'operator': conversion from 'type1:field_bits' to 'type2:field_bits', possible loss of data
        /w14263                 # 'function': member function does not override any base class virtual member function
        /w14265                 # 'classname': class has virtual functions, but destructor is not virtual
        /w14287                 # 'operator': unsigned/negative constant mismatch
        /we4289                 # nonstandard extension used: 'variable': loop control variable declared in the for-loop is used outside the for-loop scope
        /w14296                 # 'operator': expression is always 'boolean_value'
        /w14311                 # 'variable': pointer truncation from 'type1' to 'type2'
        /w14545                 # expression before comma evaluates to a function which is missing an argument list
        /w14546                 # function call before comma missing argument list
        /w14547                 # 'operator': operator before comma has no effect; expected operator with side-effect
        /w14549                 # 'operator': operator before comma has no effect; did you intend 'operator'?
        /w14555                 # expression has no effect; expected expression with side-effect
        /w14619                 # pragma warning: there is no warning number 'number'
        /w14640                 # Enable warning on thread un-safe static member initialization
        /w14826                 # Conversion from 'type1' to 'type2' is sign-extended
        /w14905                 # wide string literal cast to 'LPSTR'
        /w14906                 # string literal cast to 'LPWSTR'
        /w14928                 # illegal copy-initialization; more than one user-defined conversion has been implicitly applied

        # Disable some overly pedantic warnings
        /wd4100                 # unreferenced formal parameter (too noisy for C)
        /wd4127                 # conditional expression is constant (common in macros)
        /wd4201                 # nonstandard extension used: nameless struct/union
        /wd4204                 # nonstandard extension used: non-constant aggregate initializer
        /wd4706                 # assignment within conditional expression (sometimes intentional)

        # Security and quality
        /sdl                    # Enable additional security checks
        /permissive-            # Standards conformance mode
        /utf-8                  # Set source and execution character sets to UTF-8
        /volatile:iso           # Use ISO C++ volatile semantics
    )

    set(CLANG_WARNINGS
        -Wall                   # Enable most warnings
        -Wextra                 # Enable extra warnings
        -Wpedantic              # Issue warnings for non-standard C
        -Wshadow                # Warn when variable shadows another
        -Wcast-align            # Warn for potential performance problems with casts
        -Wunused                # Warn on anything being unused
        -Wconversion            # Warn on type conversions that may lose data
        -Wsign-conversion       # Warn on sign conversions
        -Wnull-dereference      # Warn if null dereference is detected
        -Wdouble-promotion      # Warn if float is implicitly promoted to double
        -Wformat=2              # Warn on security issues around functions that format output
        -Wimplicit-fallthrough  # Warn on implicit fallthrough in switch statements

        # C-specific warnings
        -Wstrict-prototypes     # Warn if function declared without specifying argument types
        -Wmissing-prototypes    # Warn if global function defined without previous prototype
        -Wold-style-definition  # Warn if old-style (K&R) function definition is used
        -Wbad-function-cast     # Warn when function call is cast to non-matching type

        # Additional useful warnings
        -Wwrite-strings         # Warn when string constants are written to
        -Wpointer-arith         # Warn about suspicious pointer arithmetic
        -Wcast-qual             # Warn when cast removes const qualifier
        -Wswitch-enum           # Warn when switch on enum doesn't handle all values
        -Wundef                 # Warn if undefined identifier is evaluated in #if directive
        -Wredundant-decls       # Warn if anything is declared more than once
        -Wmissing-include-dirs  # Warn if user-supplied include directory doesn't exist

        # Float and arithmetic warnings
        -Wfloat-equal           # Warn if floating-point values used in equality comparisons

        # Clang-specific useful warnings
        -Wdocumentation         # Warn about issues in documentation comments
        -Wcomma                 # Warn about suspicious comma expressions
        -Wassign-enum           # Warn about assigning enum values to variables of different enum type
        -Wconditional-uninitialized  # Warn about variables that may be uninitialized

        # Style warnings (optional, can be removed if too pedantic)
        -Wno-unused-parameter   # Don't warn about unused parameters (common in callbacks)
    )

    set(GCC_WARNINGS
	-Wall                   # Enable most warnings
        -Wextra                 # Enable extra warnings
        -Wpedantic              # Issue warnings for non-standard C
        -Wshadow                # Warn when variable shadows another
        -Wcast-align            # Warn for potential performance problems with casts
        -Wunused                # Warn on anything being unused
        -Wconversion            # Warn on type conversions that may lose data
        -Wsign-conversion       # Warn on sign conversions
        -Wnull-dereference      # Warn if null dereference is detected
        -Wdouble-promotion      # Warn if float is implicitly promoted to double
        -Wformat=2              # Warn on security issues around functions that format output
        -Wimplicit-fallthrough  # Warn on implicit fallthrough in switch statements

        # C-specific warnings
        -Wstrict-prototypes     # Warn if function declared without specifying argument types
        -Wmissing-prototypes    # Warn if global function defined without previous prototype
        -Wold-style-definition  # Warn if old-style (K&R) function definition is used
        -Wbad-function-cast     # Warn when function call is cast to non-matching type

        # Additional useful warnings
        -Wwrite-strings         # Warn when string constants are written to
        -Wpointer-arith         # Warn about suspicious pointer arithmetic
        -Wcast-qual             # Warn when cast removes const qualifier
        -Wswitch-enum           # Warn when switch on enum doesn't handle all values
        -Wundef                 # Warn if undefined identifier is evaluated in #if directive
        -Wredundant-decls       # Warn if anything is declared more than once
        -Wmissing-include-dirs  # Warn if user-supplied include directory doesn't exist

        # Float and arithmetic warnings
        -Wfloat-equal           # Warn if floating-point values used in equality comparisons

        # GCC-specific warnings not in Clang
        -Wmisleading-indentation    # Warn if indentation implies blocks where none exist
        -Wduplicated-cond           # Warn if if/else chain has duplicated conditions
        -Wduplicated-branches       # Warn if if/else branches have duplicated code
        -Wlogical-op                # Warn about logical operations being used where bitwise were probably wanted

        # Additional GCC warnings
        -Wformat-overflow=2         # Warn about buffer overflow in formatted I/O functions
        -Wformat-truncation=2       # Warn about truncation in formatted I/O functions
        -Wstringop-overflow=4       # Warn about buffer overflow in string functions
        -Walloc-zero                # Warn about suspicious allocations of zero bytes
        -Warith-conversion          # Warn about implicit conversions in arithmetic

        # Remove warnings that GCC doesn't support
        -Wno-unknown-pragmas        # Don't warn about pragmas GCC doesn't recognize
    )

    # Warning flags that should be errors (optional - uncomment if desired)
    set(WARNINGS_AS_ERRORS
        # -Werror                 # Treat all warnings as errors
        # -Werror=vla             # Treat VLA usage as error (VLAs not in C++ and problematic)
        # -Werror=implicit-function-declaration  # Treat implicit function declarations as errors
    )

    if(MSVC)
        set(PROJECT_WARNINGS_C ${MSVC_WARNINGS})
    elseif(CMAKE_C_COMPILER_ID MATCHES ".*Clang")
        set(PROJECT_WARNINGS_C ${CLANG_WARNINGS})
    elseif(CMAKE_C_COMPILER_ID STREQUAL "GNU")
        set(PROJECT_WARNINGS_C ${GCC_WARNINGS})
    else()
        message(WARNING "No compiler warnings set for '${CMAKE_C_COMPILER_ID}' compiler.")
    endif()

    # Apply warnings to target
    target_compile_options(${TARGET_NAME} PRIVATE ${PROJECT_WARNINGS_C})

    # Optional: Add warnings as errors
    # target_compile_options(${TARGET_NAME} PRIVATE ${WARNINGS_AS_ERRORS})
endfunction()

# ============================================================================
# Usage Examples
# ============================================================================

# Example: Direct usage with function
# add_library(mylib src/mylib.c)
# target_set_warnings(mylib)

# ============================================================================
# Sanitizer Support (for testing builds)
# ============================================================================

function(enable_sanitizers TARGET_NAME)
    if(CMAKE_C_COMPILER_ID MATCHES ".*Clang" OR CMAKE_C_COMPILER_ID STREQUAL "GNU")
	option(ENABLE_ASAN "Enable Address Sanitizer" ON)
	option(ENABLE_UBSAN "Enable Undefined Behavior Sanitizer" ON)
	option(ENABLE_TSAN "Enable Thread Sanitizer" ON)
	option(ENABLE_MSAN "Enable Memory Sanitizer" ON)

        set(SANITIZER_FLAGS "")

        if(ENABLE_ASAN)
            list(APPEND SANITIZER_FLAGS -fsanitize=address -fno-omit-frame-pointer)
            message(STATUS "Address Sanitizer enabled")
        endif()

        if(ENABLE_UBSAN)
            list(APPEND SANITIZER_FLAGS -fsanitize=undefined)
            message(STATUS "Undefined Behavior Sanitizer enabled")
        endif()

        if(ENABLE_TSAN)
            list(APPEND SANITIZER_FLAGS -fsanitize=thread)
            message(STATUS "Thread Sanitizer enabled")
        endif()

        if(ENABLE_MSAN)
            list(APPEND SANITIZER_FLAGS -fsanitize=memory -fno-omit-frame-pointer)
            message(STATUS "Memory Sanitizer enabled")
        endif()

        if(SANITIZER_FLAGS)
            target_compile_options(${TARGET_NAME} PRIVATE ${SANITIZER_FLAGS})
            target_link_options(${TARGET_NAME} PRIVATE ${SANITIZER_FLAGS})
        endif()
    endif()
endfunction()

# ============================================================================
# Static Analysis Support
# ============================================================================

option(ENABLE_CLANG_TIDY "Enable clang-tidy analysis" ON)
option(ENABLE_CPPCHECK "Enable cppcheck analysis" ON)
option(ENABLE_CLANG_FORMAT "Enable clang-format support" ON)

if(ENABLE_CLANG_TIDY)
    find_program(CLANG_TIDY_EXE NAMES "clang-tidy")
    if(CLANG_TIDY_EXE)
        set(CMAKE_C_CLANG_TIDY
            ${CLANG_TIDY_EXE};
            -checks=-*,readability-*,performance-*,portability-*,bugprone-*;
            -warnings-as-errors=*;
        )
        message(STATUS "clang-tidy enabled")
    else()
        message(WARNING "clang-tidy requested but not found")
    endif()
endif()

if(ENABLE_CPPCHECK)
    find_program(CPPCHECK_EXE NAMES "cppcheck")
    if(CPPCHECK_EXE)
        set(CMAKE_C_CPPCHECK
            ${CPPCHECK_EXE};
            --enable=all;
            --suppress=missingIncludeSystem;
            --inline-suppr;
            --std=c99;
        )
        message(STATUS "cppcheck enabled")
    else()
        message(WARNING "cppcheck requested but not found")
    endif()
endif()

# ============================================================================
# clang-format Support
# ============================================================================

if(ENABLE_CLANG_FORMAT)
    find_program(CLANG_FORMAT_EXE NAMES "clang-format")
    if(CLANG_FORMAT_EXE)
        # Collect all source files
        file(GLOB_RECURSE ALL_SOURCE_FILES
            ${CMAKE_SOURCE_DIR}/src/*.c
            ${CMAKE_SOURCE_DIR}/src/*.h
            ${CMAKE_SOURCE_DIR}/include/*.h
            ${CMAKE_SOURCE_DIR}/test/*.c
        )

        # Format target - formats all files in place
        add_custom_target(format
            COMMAND ${CLANG_FORMAT_EXE} -i ${ALL_SOURCE_FILES}
            WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
            COMMENT "Running clang-format on all source files"
        )

        # Format-check target - checks if files need formatting (CI/CD)
        add_custom_target(format-check
            COMMAND ${CLANG_FORMAT_EXE} --dry-run --Werror ${ALL_SOURCE_FILES}
            WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
            COMMENT "Checking code formatting with clang-format"
        )

        message(STATUS "clang-format enabled - use 'cmake --build build --target format' to format code")
    else()
        message(WARNING "clang-format requested but not found")
    endif()
endif()

# ============================================================================
# define the library to be all sources in src directory
# ============================================================================
# C_SOURCES becomes all the c files
file(GLOB C_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c")

add_library(meowgorithms ${C_SOURCES})
# I made this function up above to change based on 
target_set_warnings(meowgorithms)
target_include_directories(meowgorithms PUBLIC include)
