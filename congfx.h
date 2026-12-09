/*
Copyright 2021-25 Abhishek Mishra <neolateral.in>

Permission is hereby granted, free of charge, to any person obtaining a copy of
this software and associated documentation files (the “Software”), to deal in
the Software without restriction, including without limitation the rights to
use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
the Software, and to permit persons to whom the Software is furnished to do so,
subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED “AS IS”, WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
*/

/**
 * @file congfx.h
 * @brief A simple graphics library for the terminal.
 *
 * This library provides a simple graphics library for the terminal.
 **/

/*
********************************************************************************
***************************** VERSION HISTORY **********************************
********************************************************************************

Date       | Version | Comments
--------------------------------------------------------------------------------
2025/02/01 | 0.1a    | An initial internal release trying out various
           |         | experiments. At this time, not sure if this will ever be
           |         | good enough to release.

********************************************************************************
********************************************************************************
*/

/*
********************************************************************************
********************************** README **************************************
********************************************************************************
ConGfx - A simple graphics exploration library for the terminal.

This graphics exploration library is inspired by p5.js, love2d, and the kilo
text editor and corresponding tutorial to build an editor for the terminal from
scratch.

I've noticed that terminals over time have become quite capable, and looking at
the cool things being built for the terminal I wondered how far I could go in
building p5.js or love2d like game/graphics loop. Can we draw stuff on the
terminal and refresh the drawing fast enough to create the illusion of moving
pictures.

********************************************************************************
********************************************************************************
*/

#ifndef __CONGFX_H__
#define __CONGFX_H__

#if defined(_WIN32)
#define CG_PLATFORM_WINDOWS 1
#else
#define CG_PLATFORM_WINDOWS 0
#endif

#if defined(__unix__) || defined(__APPLE__)
#define CG_PLATFORM_POSIX 1
#else
#define CG_PLATFORM_POSIX 0
#endif

#if !CG_PLATFORM_WINDOWS && !CG_PLATFORM_POSIX
#error Unsupported platform
#endif

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>
#include <locale.h>
#include <math.h>
#include <errno.h>
#include <ctype.h>

#if CG_PLATFORM_WINDOWS
#include <windows.h>
#define sscanf sscanf_s
#elif CG_PLATFORM_POSIX
#include <unistd.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#else
#error Unsupported platform
#endif

// defaults
#define _CG_DEFAULT_FPS 30 // times per second
#define _CG_DEFAULT_BACKGROUND_CHAR ' '

#define _CG_CALLOC calloc
#define _CG_REALLOC realloc
#define _CG_FREE free

#define _CG_TERM_COMMAND_BUFFER_START_SIZE 10 * 1024
#define _CG_TERM_COMMAND_BUFFER_FLUSH_LIMIT (_CG_TERM_COMMAND_BUFFER_START_SIZE - 1)

// Define some useful keys
typedef enum
{
    CG_KEY_NONE = 0,
    CG_KEY_UNKNOWN,
    CG_KEY_ALPHANUM,
    CG_KEY_ESCAPE,
    CG_KEY_ENTER,
    CG_KEY_UP,
    CG_KEY_DOWN,
    CG_KEY_RIGHT,
    CG_KEY_LEFT
} cg_key_type_t;

#define _CG_TERM_KEY_ESCAPE '\x1b'

/*--------- BEGIN TYPE DEFINITIONS -----------*/

/**
 * The default character type used in the congfx programs
 * are wide characters (char).
 */
typedef char cg_char;

/**
 * The default string type used in the congfx programs
 * are wide strings (char).
 */
typedef cg_char *cg_string;

/**
 * The default integer type used in the congfx programs
 * are long integers (long).
 */
typedef long cg_int;

/**
 * The default unsigned integer type used in the congfx programs
 * are unsigned long integers (unsigned long).
 */
typedef unsigned long cg_uint;

/**
 * The default number type used in the congfx programs
 * are long double (long double).
 */
typedef long double cg_number;

/**
 * Define a colour type.
 */
typedef struct
{
    cg_uint r;
    cg_uint g;
    cg_uint b;
} cg_rgb_t;

/**
 * Define a cell contents type
 */
typedef struct
{
    cg_char c;
    cg_rgb_t bg;
    cg_rgb_t fg;
} cg_cell_t;

/**
 * Define a canvas type
 */
typedef struct
{
    cg_uint width;
    cg_uint height;
    cg_cell_t *cells;
} cg_canvas_t;

// Vector type

/**
 * The default vector type used in the congfx programs
 * are arrays of long double (long double *).
 */
typedef cg_number *vec2;

/**
 * A structure to hold a command buffer for the terminal.
 */
typedef struct
{
    cg_char *buffer;
    size_t length;
    size_t size;
} _cg_term_command_buffer_t;

/*--------- END TYPE DEFINITIONS -----------*/

/*--------- BEGIN PUBLIC FUNCTION PROTOTYPES -----------*/

/*+++++++++ BEGIN Cell TYPE FUNCTIONS +++++++++*/

/**
 * Compare two colours.
 *
 * @param colour1 The first colour to compare.
 * @param colour2 The second colour to compare.
 * @return 0 if the colours are equal, -1 otherwise.
 */
int cg_compare_colour(cg_rgb_t colour1, cg_rgb_t colour2);

/**
 * Create a new cell with the given character and colours.
 *
 * @param c The character to display in the cell.
 * @param bg The background colour of the cell.
 * @param fg The foreground colour of the cell.
 * @return The new cell.
 */
cg_cell_t *cg_make_cell(cg_char c, cg_rgb_t bg, cg_rgb_t fg);

/**
 * Get the background colour of a cell.
 *
 * @param cell The cell to get the background colour of.
 * @return The background colour of the cell.
 */
cg_rgb_t cg_get_cell_bg(cg_cell_t *cell);

/**
 * Get the foreground colour of a cell.
 *
 * @param cell The cell to get the foreground colour of.
 * @return The foreground colour of the cell.
 */
cg_rgb_t cg_get_cell_fg(cg_cell_t *cell);

/**
 * Get the character of a cell.
 *
 * @param cell The cell to get the character of.
 * @return The character of the cell.
 */
cg_char cg_get_cell_char(cg_cell_t *cell);

/**
 * Set the background colour of a cell.
 *
 * @param cell The cell to set the background colour of.
 * @param bg The background colour to set.
 */
void cg_set_cell_bg(cg_cell_t *cell, cg_rgb_t bg);

/**
 * Set the foreground colour of a cell.
 *
 * @param cell The cell to set the foreground colour of.
 * @param fg The foreground colour to set.
 */
void cg_set_cell_fg(cg_cell_t *cell, cg_rgb_t fg);

/**
 * Set the character of a cell.
 *
 * @param cell The cell to set the character of.
 * @param c The character to set.
 */
void cg_set_cell_char(cg_cell_t *cell, cg_char c);

/**
 * Dispose of a cell.
 *
 * @param cell The cell to dispose of.
 */
void cg_dispose_cell(cg_cell_t *cell);

/**
 * Compare two cells.
 *
 * @param cell1 The first cell to compare.
 * @param cell2 The second cell to compare.
 * @return 0 if the cells are equal, -1 otherwise.
 */
int cg_compare_cells(cg_cell_t *cell1, cg_cell_t *cell2);

/*+++++++++ END Cell TYPE FUNCTIONS +++++++++*/

/*+++++++++ BEGIN Canvas TYPE FUNCTIONS +++++++++*/

/**
 * Create a new canvas with the given width and height.
 *
 * @param w The width of the canvas.
 * @param h The height of the canvas.
 * @return The new canvas.
 */
cg_canvas_t *cg_make_canvas(cg_uint w, cg_uint h);

/**
 * Get the cell at the given coordinates in the canvas.
 *
 * @param canvas The canvas to get the cell from.
 * @param x The x-coordinate of the cell.
 * @param y The y-coordinate of the cell.
 * @return The cell at the given coordinates.
 */
cg_cell_t *cg_get_cell(cg_canvas_t *canvas, cg_uint x, cg_uint y);

/**
 * Dispose of a canvas.
 *
 * @param canvas The canvas to dispose of.
 */
void cg_dispose_canvas(cg_canvas_t *canvas);

/*+++++++++ END Canvas TYPE FUNCTIONS +++++++++*/

/*+++++++++ BEGIN String TYPE FUNCTIONS +++++++++*/

/**
 * Create a new string of a given length.
 *
 * @param length The length of the string.
 * @return The new string.
 */
cg_string cg_make_string(cg_uint length);

/**
 * Dispose of a string.
 *
 * @param s The string to dispose of.
 */
void cg_dispose_string(cg_string s);

/*+++++++++ END String TYPE FUNCTIONS +++++++++*/

/*+++++++++ BEGIN Number TYPE FUNCTIONS +++++++++*/

/**
 * Convert a number to an unsigned integer.
 *
 * @param x The number to convert.
 * @return The unsigned integer value of the number.
 */
cg_uint cg_number_to_uinteger(cg_number x);

// number utility functions

/**
 * Generate a random integer between two values.
 *
 * @param from The lower bound of the random integer.
 * @param to The upper bound of the random integer.
 * @return The random integer.
 */
int cg_rand_int(int from, int to);

/*+++++++++ END Number TYPE FUNCTIONS +++++++++*/

/*+++++++++ BEGIN math FUNCTIONS +++++++++*/

int cg_clamp(int x, int min, int max); // Clamp a value between a minimum and maximum value
/*+++++++++ END math FUNCTIONS +++++++++*/

/*+++++++++ BEGIN ERROR REPORTING UTILITY FUNCTIONS +++++++++*/

// Error reporting functions

/**
 * Print an error message and exit the program.
 *
 * @param message The error message to print.
 * @param code The error code to exit with.
 */
void cg_err_fatal(cg_string message, cg_uint code);

/**
 * Print an error message and exit the program with a default error code.
 *
 * @param message The error message to print.
 */
void cg_err_fatal_msg(cg_string message);

/*+++++++++ END ERROR REPORTING UTILITY FUNCTIONS +++++++++*/

/*+++++++++ BEGIN LIFECYCLE FUNCTIONS +++++++++*/

/**
 * Create a graphics system with the given width and height.
 *
 * @param w width
 * @param h height
 * @return int error code
 */
int cg_create_graphics(cg_uint w, cg_uint h);

/**
 * Create a graphics system in fullscreen mode.
 *
 * @return int error code
 */
int cg_create_graphics_fullscreen();

/**
 * Begin the drawing process. Call before running any draw commands, inside the draw loop
 */
void cg_begin_draw();

/**
 * End the drawing process. Call after running all draw commands, inside the draw loop
 */
void cg_end_draw();

/**
 * Destroy the graphics system
 */
void cg_destroy_graphics();

/**
 * Exit the graphics system
 */
void cg_exit_graphics();

/**
 *
 * Check if the graphics system should exit
 *
 * @return int (1 if should exit, 0 otherwise)
 */
int cg_should_exit();

/**
 * Get the delta time in microseconds.
 *
 * @return cg_uint delta time in microseconds
 */
cg_uint cg_get_deltatime_micros();

/**
 * Get the delta time in milliseconds.
 *
 * @return cg_uint delta time in milliseconds
 */
cg_uint cg_get_deltatime_millis();

/**
 * The default delta time function returns
 * the delta time in milliseconds.
 */
#define cg_get_deltatime cg_get_deltatime_millis

/*+++++++++ END LIFECYCLE FUNCTIONS +++++++++*/

/*+++++++++ BEGIN Graphics FUNCTIONS +++++++++*/

// Graphics System functions
void cg_no_loop();

void cg_loop();

void cg_frame_rate(cg_uint fps);

// Terminal utility functions
void cg_cls();

void cg_home();

/*========= BEGIN Graphics Canvas FUNCTIONS =========*/
// Canvas functions
void cg_create_canvas(cg_uint w, cg_uint h);
void cg_background(cg_rgb_t c);
void cg_stroke(cg_rgb_t c);
void cg_fill(cg_rgb_t c);
void cg_set_colour(cg_rgb_t c);
void cg_show_canvas();
void cg_swap_canvas();
void cg_clear_canvas();
/*========= END Graphics Canvas FUNCTIONS =========*/

/*========= BEGIN Graphics Drawing FUNCTIONS =========*/

// drawing functions
void cg_point(cg_uint x1, cg_uint y1);
void cg_point_char(cg_uint x1, cg_uint y1, cg_char c);
void cg_line(cg_uint x1, cg_uint y1, cg_uint x2, cg_uint y2);
void cg_rect(cg_uint x1, cg_uint y1, cg_uint width, cg_uint height);
void cg_text(cg_char *t, cg_uint x, cg_uint y);

/**
 * Set the draw character used by drawing functions.
 *
 * @param c The character to use for drawing
 */
void cg_set_draw_char(cg_char c);

/**
 * Get the current draw character.
 *
 * @return The current draw character
 */
cg_char cg_get_draw_char();

/*========= END Graphics Drawing FUNCTIONS =========*/

/*+++++++++ BEGIN Internal Drawing FUNCTIONS +++++++++*/

/**
 * Internal implementation of point drawing.
 * If c is NULL, uses the current draw_char; otherwise uses the provided character.
 *
 * @param x1 The x-coordinate
 * @param y1 The y-coordinate
 * @param c Pointer to character to draw, or NULL to use draw_char
 */
void _cg_point_impl(cg_uint x1, cg_uint y1, const cg_char *c);

/*+++++++++ END Internal Drawing FUNCTIONS +++++++++++*/

/*+++++++++ END Graphics FUNCTIONS +++++++++*/

/*+++++++++ BEGIN Input FUNCTIONS +++++++++*/

typedef struct
{
    cg_key_type_t key;
    cg_char char_value;
} cg_keyboard_input_t;

cg_keyboard_input_t cg_get_key_pressed();
int cg_is_key_pressed(cg_key_type_t key);

/*+++++++++ END Input FUNCTIONS +++++++++*/

/*--------- END PUBLIC FUNCTION PROTOTYPES -----------*/

/*--------- BEGIN PUBLIC VARIABLES -----------*/

cg_uint width;
cg_uint height;

/*--------- END PUBLIC VARIABLES -----------*/

/*--------- BEGIN PRIVATE VARIABLES -----------*/

// system variables

typedef struct
{
    cg_char read_buf[20];
    cg_keyboard_input_t keys_pressed[128];
    cg_uint key_counter;
    struct timespec start_time, prev_time, current_time, after_draw_time;
    cg_uint delta_time_ideal;
    cg_uint dt;
    cg_uint should_exit;
#if CG_PLATFORM_WINDOWS
    DWORD _cg_orig_in_mode;
    HANDLE _cg_hin;
    HANDLE _cg_hout;
    LARGE_INTEGER _cg_qpc_freq;
#endif
} _cg_graphics_context_t;

_cg_graphics_context_t *_cg_gfx_context = NULL;

int _loop = 1;
cg_uint _fps = _CG_DEFAULT_FPS;
cg_char background_char = _CG_DEFAULT_BACKGROUND_CHAR;
cg_char draw_char = '#';
cg_rgb_t default_bg_colour = {0, 0, 0};
cg_rgb_t default_fg_colour = {255, 255, 255};
cg_rgb_t background_colour = {0, 0, 0};
cg_rgb_t stroke_colour = {255, 255, 255};
cg_rgb_t fill_colour = {255, 255, 255};
// canvas variables for the current and previous canvas
cg_canvas_t *canvas_previous = NULL;
cg_canvas_t *canvas_current = NULL;

// command buffer for the terminal
_cg_term_command_buffer_t *_cg_buffer = NULL;

typedef struct
{
    cg_char str[4];
    size_t len;
} _cg_num_str_t;

_cg_num_str_t _cg_num_lookup[256];

/*--------- END PRIVATE VARIABLES -----------*/

/*--------- BEGIN INTERNAL FUNCTION PROTOTYPES -----------*/

// Internal terminal utility functions
/**
 * Enable raw mode for the terminal.
 * see https://viewsourcecode.org/snaptoken/kilo/02.enteringRawMode.html
 */
void _cg_term_enable_raw_mode();

/**
 * Disable raw mode for the terminal.
 * see https://viewsourcecode.org/snaptoken/kilo/02.enteringRawMode.html
 */
void _cg_term_disable_raw_mode();

// Platform specific versions
#if CG_PLATFORM_WINDOWS
void _cg_win_term_enable_raw_mode();
void _cg_win_term_disable_raw_mode();
int _cg_win_get_cursor_position(int *rows, int *cols);
int _cg_win_get_window_size(int *rows, int *cols);
void _cg_win_read_key();

DWORD _cg_win_orig_in_mode = 0;
HANDLE _cg_win_hin = INVALID_HANDLE_VALUE;
int _cg_win_raw_mode_enabled = 0;

void _cg_win_time_init(void)
{
    QueryPerformanceFrequency(&(_cg_gfx_context->_cg_qpc_freq));
}

void _cg_win_clock_gettime(struct timespec *ts)
{
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);

    double seconds = (double)counter.QuadPart /
                     (double)((_cg_gfx_context->_cg_qpc_freq).QuadPart);

    ts->tv_sec = (time_t)seconds;
    ts->tv_nsec = (long)((seconds - ts->tv_sec) * 1e9);
}

int _cg_win_nanosleep(const struct timespec *req, struct timespec *rem)
{
    (void)rem; // Windows Sleep has no remaining-time reporting

    DWORD ms =
        (DWORD)(req->tv_sec * 1000 +
                req->tv_nsec / 1000000);

    Sleep(ms);
    return 0;
}

#endif

#if CG_PLATFORM_POSIX
void _cg_posix_term_enable_raw_mode();
void _cg_posix_term_disable_raw_mode();
int _cg_posix_get_cursor_position(int *rows, int *cols);
int _cg_posix_get_window_size(int *rows, int *cols);
void _cg_posix_read_key();

struct termios orig_termios;
int _cg_term_orig_flags;

#endif

/**
 * Create a new command buffer for the terminal.
 *
 * @param buffer The command buffer to create.
 * @return 0 if successful, -1 otherwise.
 */
int _cg_term_create_command_buffer(_cg_term_command_buffer_t **buffer);

/**
 * Expand the command buffer for the terminal.
 *
 * @param buffer The command buffer to expand.
 * @param more_required The additional space required.
 * @return 0 if successful, -1 otherwise.
 */
int _cg_term_expand_command_buffer(_cg_term_command_buffer_t *buffer, size_t more_required);

/**
 * Dispose of a command buffer for the terminal.
 *
 * @param buffer The command buffer to dispose of.
 */
void _cg_term_dispose_command_buffer(_cg_term_command_buffer_t *buffer);

/**
 * Add a command to the command buffer for the terminal.
 *
 * @param buffer The command buffer to add to.
 * @param command The command to add.
 * @param length The length of the command. (if 0, then the length is calculated)
 * @return 0 if successful, -1 otherwise.
 */
int _cg_term_buffer_command(_cg_term_command_buffer_t *buffer,
                            cg_string command, size_t length);

/**
 * Flush the command buffer for the terminal.
 * The commands are written to the terminal, and the buffer is reset.
 *
 * @param buffer The command buffer to flush.
 * @return 0 if successful, -1 otherwise.
 */
int _cg_term_flush_command_buffer(_cg_term_command_buffer_t *buffer);

/**
 * Reset the terminal to its default state.
 */
void _cg_term_reset();

void _cg_term_set_foreground_colour(cg_rgb_t colour);

void _cg_term_set_background_colour(cg_rgb_t colour);

void _cg_term_move_to(cg_uint x, cg_uint y);

void _cg_term_write_char(cg_char c);

void _cg_hide_cursor();

void _cg_show_cursor();

/**
 * Get the cursor position in the terminal.
 * see https://viewsourcecode.org/snaptoken/kilo/03.rawInputAndOutput.html#window-size-the-hard-way
 * @param rows The row position of the cursor.
 * @param cols The column position of the cursor.
 * @return 0 if successful, -1 otherwise.
 */
int _cg_get_cursor_position(int *rows, int *cols);

/**
 * Get the window size of the terminal.
 * see https://viewsourcecode.org/snaptoken/kilo/03.rawInputAndOutput.html#window-size-the-hard-way
 * @param rows The number of rows in the terminal.
 * @param cols The number of columns in the terminal.
 * @return 0 if successful, -1 otherwise.
 */
int _cg_get_window_size(int *rows, int *cols);

/**
 * Read a key press from the terminal.
 */
void _cg_read_key();

// internal functions

/**
 * Calculate the difference in time between two timespec structures.
 *
 * @param time1 The first time.
 * @param time2 The second time.
 * @return The difference in time in microseconds.
 */
cg_uint _diff_time_micros(struct timespec time1, struct timespec time2);

void _cg_clock_get_time(struct timespec *t);

void _cg_init_num_lookup();

/*--------- END INTERNAL FUNCTION PROTOTYPES -----------*/

#ifdef CONGFX_IMPLEMENTATION

int cg_compare_colour(cg_rgb_t colour1, cg_rgb_t colour2)
{
    if (colour1.r != colour2.r || colour1.g != colour2.g || colour1.b != colour2.b)
    {
        return -1;
    }
    return 0;
}

cg_cell_t *cg_make_cell(cg_char c, cg_rgb_t bg, cg_rgb_t fg)
{
    cg_cell_t *cell = (cg_cell_t *)_CG_CALLOC(1, sizeof(cg_cell_t));
    if (cell == NULL)
    {
        printf("FATAL Error: Unable to allocate cg_cell_t.\n");
        exit(-1);
    }
    cell->c = c;
    cell->bg = bg;
    cell->fg = fg;
    return cell;
}

cg_rgb_t cg_get_cell_bg(cg_cell_t *cell)
{
    if (cell != NULL)
    {
        return cell->bg;
    }
    return (cg_rgb_t){0, 0, 0};
}

cg_rgb_t cg_get_cell_fg(cg_cell_t *cell)
{
    if (cell != NULL)
    {
        return cell->fg;
    }
    return (cg_rgb_t){255, 255, 255};
}

cg_char cg_get_cell_char(cg_cell_t *cell)
{
    if (cell != NULL)
    {
        return cell->c;
    }
    return ' ';
}

void cg_set_cell_bg(cg_cell_t *cell, cg_rgb_t bg)
{
    if (cell != NULL)
    {
        cell->bg = bg;
    }
}

void cg_set_cell_fg(cg_cell_t *cell, cg_rgb_t fg)
{
    if (cell != NULL)
    {
        cell->fg = fg;
    }
}

void cg_set_cell_char(cg_cell_t *cell, cg_char c)
{
    if (cell != NULL)
    {
        cell->c = c;
    }
}

void cg_dispose_cell(cg_cell_t *cell)
{
    if (cell != NULL)
    {
        _CG_FREE(cell);
    }
}

int cg_compare_cells(cg_cell_t *cell1, cg_cell_t *cell2)
{
    if (cell1 == NULL && cell2 == NULL)
    {
        return 0;
    }
    if (cell1 == NULL || cell2 == NULL)
    {
        return -1;
    }
    if (cell1->c != cell2->c)
    {
        return -1;
    }
    if (cell1->bg.r != cell2->bg.r || cell1->bg.g != cell2->bg.g || cell1->bg.b != cell2->bg.b)
    {
        return -1;
    }
    if (cell1->fg.r != cell2->fg.r || cell1->fg.g != cell2->fg.g || cell1->fg.b != cell2->fg.b)
    {
        return -1;
    }
    return 0;
}

cg_canvas_t *cg_make_canvas(cg_uint w, cg_uint h)
{
    cg_canvas_t *canvas = (cg_canvas_t *)_CG_CALLOC(1, sizeof(cg_canvas_t));
    if (canvas == NULL)
    {
        printf("FATAL Error: Unable to allocate cg_canvas_t.\n");
        exit(-1);
    }
    canvas->width = w;
    canvas->height = h;
    canvas->cells = (cg_cell_t *)_CG_CALLOC(w * h, sizeof(cg_cell_t));
    if (canvas->cells == NULL)
    {
        printf("FATAL Error: Unable to allocate cg_cell_t array.\n");
        exit(-1);
    }

    // initialize cells
    cg_cell_t default_cell = {_CG_DEFAULT_BACKGROUND_CHAR, default_bg_colour, default_fg_colour};
    for (cg_uint i = 0; i < h; i++)
    {
        for (cg_uint j = 0; j < w; j++)
        {
            canvas->cells[(i * w) + j] = default_cell;
        }
    }
    return canvas;
}

cg_cell_t *cg_get_cell(cg_canvas_t *canvas, cg_uint x, cg_uint y)
{
    if (canvas == NULL)
    {
        return NULL;
    }
    if (x >= canvas->width || y >= canvas->height)
    {
        return NULL;
    }
    return &(canvas->cells[(y * canvas->width) + x]);
}

void cg_dispose_canvas(cg_canvas_t *canvas)
{
    if (canvas != NULL)
    {
        if (canvas->cells != NULL)
        {
            _CG_FREE(canvas->cells);
        }
        _CG_FREE(canvas);
    }
}
cg_uint _diff_time_micros(struct timespec time1, struct timespec time2)
{
    // printf("time1 [%ld, %ld], time2[%ld, %ld]\n", time1.tv_sec, time1.tv_nsec, time2.tv_sec, time2.tv_nsec);
    cg_uint seconds_delta = (time1.tv_sec - time2.tv_sec);
    cg_int nanos_delta = (time1.tv_nsec - time2.tv_nsec);
    cg_uint delta = (seconds_delta * 1000000) + (nanos_delta / 1000);
    // printf("seconds_delta = %lu, nanos_delta = %ld, delta = %lu\n", seconds_delta, nanos_delta, delta);
    return delta;
}

void cg_err_fatal(cg_string message, cg_uint code)
{
    printf("FATAL: %s\n", message);
    exit(code);
}

void cg_err_fatal_msg(cg_string message)
{
    cg_err_fatal(message, -1);
}

cg_uint cg_number_to_uinteger(cg_number x)
{
    if (x < 0)
    {
        return 0;
    }
    else
    {
        return (cg_uint)x;
    }
}

// type utility functions
cg_string cg_make_string(cg_uint length)
{
    cg_string s = (cg_string)_CG_CALLOC(length + 1, sizeof(cg_char));
    if (s == NULL)
    {
        printf("FATAL Error: Unable to allocate cg_string.\n");
        exit(-1);
    }
    return s;
}

void cg_dispose_string(cg_string s)
{
    if (s != NULL)
    {
        _CG_FREE(s);
    }
}

int cg_rand_int(int from, int to)
{
    int num = (rand() % (to - from + 1)) + from;
    return num;
}

int cg_clamp(int x, int min, int max)
{
    if (x < min)
    {
        return min;
    }
    if (x > max)
    {
        return max;
    }
    return x;
}

void cg_no_loop()
{
    _loop = 0;
}

void cg_loop()
{
    _loop = 1;
}

void cg_frame_rate(cg_uint fps)
{
    if (fps > 0 && fps < 100)
    {
        _fps = fps;
    }
    else
    {
        printf("FATAL: Invalid fps [%lu], should be in range (0, 100). \n", fps);
        exit(-1);
    }
}

// terminal utility functions
void cg_cls()
{
    printf("\033[2J");
}

void cg_home()
{
    printf("\033[H");
}

void _cg_term_enable_raw_mode()
{
#if CG_PLATFORM_WINDOWS
    _cg_win_term_enable_raw_mode();
#elif CG_PLATFORM_POSIX
    _cg_posix_term_enable_raw_mode();
#endif
}

void _cg_term_disable_raw_mode()
{
#if CG_PLATFORM_WINDOWS
    _cg_win_term_disable_raw_mode();
#elif CG_PLATFORM_POSIX
    _cg_posix_term_disable_raw_mode();
#endif
}

#if CG_PLATFORM_WINDOWS
void _cg_win_term_enable_raw_mode()
{
    _cg_gfx_context->_cg_hin = GetStdHandle(STD_INPUT_HANDLE);
    if (_cg_gfx_context->_cg_hin == INVALID_HANDLE_VALUE)
    {
        cg_err_fatal_msg("GetStdHandle");
    }

    if (!GetConsoleMode(_cg_gfx_context->_cg_hin, &_cg_gfx_context->_cg_orig_in_mode))
    {
        cg_err_fatal_msg("GetConsoleMode");
    }

    DWORD raw = _cg_gfx_context->_cg_orig_in_mode;

    raw &= ~(ENABLE_ECHO_INPUT);
    raw &= ~(ENABLE_LINE_INPUT);
    raw &= ~(ENABLE_PROCESSED_INPUT);
    raw &= ~(ENABLE_WINDOW_INPUT);
    raw &= ~(ENABLE_MOUSE_INPUT);

    // Optional: disable Ctrl+C handling
    raw &= ~(ENABLE_PROCESSED_INPUT);

    if (!SetConsoleMode(_cg_gfx_context->_cg_hin, raw))
    {
        cg_err_fatal_msg("SetConsoleMode");
    }

    _cg_win_hin = _cg_gfx_context->_cg_hin;
    _cg_win_orig_in_mode = _cg_gfx_context->_cg_orig_in_mode;
    _cg_win_raw_mode_enabled = 1;

    atexit(_cg_term_disable_raw_mode);

    // Enable vt100
    _cg_gfx_context->_cg_hout = GetStdHandle(STD_OUTPUT_HANDLE);

    DWORD out_mode;
    GetConsoleMode(_cg_gfx_context->_cg_hout, &out_mode);

    out_mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;

    SetConsoleMode(_cg_gfx_context->_cg_hout, out_mode);

    // Enable UTF8 in Windows
    SetConsoleOutputCP(CP_UTF8);
}

void _cg_win_term_disable_raw_mode()
{
    if (_cg_win_raw_mode_enabled && _cg_win_hin != INVALID_HANDLE_VALUE)
    {
        SetConsoleMode(_cg_win_hin, _cg_win_orig_in_mode);
        _cg_win_raw_mode_enabled = 0;
    }
}
#endif

#if CG_PLATFORM_POSIX
void _cg_posix_term_enable_raw_mode()
{
    if (tcgetattr(STDIN_FILENO, &orig_termios) == -1)
    {
        cg_err_fatal_msg("tcgetattr");
    }

    atexit(_cg_term_disable_raw_mode);
    struct termios raw = orig_termios;
    raw.c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON);
    raw.c_oflag &= ~(OPOST);
    raw.c_cflag |= (CS8);
    raw.c_lflag &= ~(ECHO | ICANON | IEXTEN | ISIG);

    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 1;

    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1)
    {
        cg_err_fatal_msg("tcsetattr");
    }

    // Get the current flags
    if ((_cg_term_orig_flags = fcntl(STDIN_FILENO, F_GETFL, 0)) == -1)
    {
        cg_err_fatal_msg("fcntl error getting flags");
    }

    // Set the flags to be non-blocking
    if ((fcntl(STDIN_FILENO, F_SETFL, _cg_term_orig_flags | O_NONBLOCK) == -1))
    {
        cg_err_fatal_msg("fcntl error setting flags");
    }
}

void _cg_posix_term_disable_raw_mode()
{
    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios) == -1)
    {
        cg_err_fatal_msg("tcsetattr");
    }

    // Reset the flags
    if (fcntl(STDIN_FILENO, F_SETFL, _cg_term_orig_flags) == -1)
    {
        cg_err_fatal_msg("fcntl error resetting flags");
    }
}
#endif

int _cg_term_create_command_buffer(_cg_term_command_buffer_t **buffer)
{
    *buffer = (_cg_term_command_buffer_t *)_CG_CALLOC(1, sizeof(_cg_term_command_buffer_t));
    if (*buffer == NULL)
    {
        return -1;
    }
    (*buffer)->buffer = (cg_char *)_CG_CALLOC(_CG_TERM_COMMAND_BUFFER_START_SIZE, sizeof(cg_char));
    if ((*buffer)->buffer == NULL)
    {
        return -1;
    }
    (*buffer)->length = 0;
    // Mark the first character as the null terminator
    (*buffer)->buffer[0] = '\0';
    (*buffer)->size = _CG_TERM_COMMAND_BUFFER_START_SIZE;
    return 0;
}

int _cg_term_expand_command_buffer(_cg_term_command_buffer_t *buffer, size_t more_required)
{
    // use realloc to expand the buffer
    size_t new_size = buffer->size + more_required;
    cg_char *new_buffer = (cg_char *)_CG_REALLOC(buffer->buffer, new_size * sizeof(cg_char));
    if (new_buffer == NULL)
    {
        return -1;
    }
    buffer->buffer = new_buffer;
    buffer->size = new_size;
    return 0;
}

void _cg_term_dispose_command_buffer(_cg_term_command_buffer_t *buffer)
{
    if (buffer != NULL)
    {
        if (buffer->buffer != NULL)
        {
            _CG_FREE(buffer->buffer);
        }
        _CG_FREE(buffer);
    }
}

int _cg_term_buffer_command(_cg_term_command_buffer_t *buffer, cg_string command, size_t length)
{
    if (buffer == NULL || command == NULL)
    {
        return -1;
    }

    size_t n = (length == 0) ? strlen(command) : length;

    size_t new_size = buffer->length + n + 1;
    if (new_size > buffer->size)
    {
        if (_cg_term_expand_command_buffer(buffer, n) == -1)
        {
            return -1;
        }
    }

    memcpy(buffer->buffer + buffer->length, command, n);
    buffer->length += n;
    buffer->buffer[buffer->length] = '\0';

    // FIXME: flushing every command; otherwise commands
    // get witten incomplete sometimes on iterm/macos term
    // which is strange, can't figure it out
#if CG_PLATFORM_WINDOWS
    if (buffer->length >= _CG_TERM_COMMAND_BUFFER_FLUSH_LIMIT)
    {
        return _cg_term_flush_command_buffer(buffer);
    }
#elif CG_PLATFORM_POSIX
    // if (buffer->length >= _CG_TERM_COMMAND_BUFFER_FLUSH_LIMIT)
    //{
    return _cg_term_flush_command_buffer(buffer);
    //}
#endif

    return 0;
}

int _cg_term_flush_command_buffer(_cg_term_command_buffer_t *buffer)
{
    if (buffer == NULL)
    {
        return 0;
    }
    if (buffer->length == 0)
    {
        return 0;
    }

    // use simple fwrite instead of expensive puts and flush
#if CG_PLATFORM_WINDOWS
    if (_cg_gfx_context == NULL)
    {
        return -1;
    }
    // fwrite(buffer->buffer, 1, buffer->length, stdout);
    DWORD written = 0;
    BOOL ok = FALSE;
    DWORD mode = 0;

    if (GetConsoleMode(_cg_gfx_context->_cg_hout, &mode))
    {
        // Real console: explicit ANSI variant avoids UNICODE macro issues
        ok = WriteConsoleA(_cg_gfx_context->_cg_hout, buffer->buffer, (DWORD)buffer->length, &written, NULL);
    }
    else
    {
        // Redirected/pipe/pseudoconsole path
        ok = WriteFile(_cg_gfx_context->_cg_hout, buffer->buffer, (DWORD)buffer->length, &written, NULL);
    }

    if (!ok || written != (DWORD)buffer->length)
    {
        return -1; // don't clear buffer on failure
    }
#elif CG_PLATFORM_POSIX
    fputs(buffer->buffer, stdout);
    fflush(stdout);
#endif
    buffer->length = 0;
    buffer->buffer[0] = '\0';
    return 0;
}

void _cg_term_reset()
{
    // the [0m code resets all terminal attributes
    _cg_term_buffer_command(_cg_buffer, "\033[0m", 4);
}

void _cg_term_set_foreground_colour(cg_rgb_t colour)
{
    _cg_term_buffer_command(_cg_buffer, "\033[38;2;", 7);
    _cg_term_buffer_command(_cg_buffer, _cg_num_lookup[colour.r & 0xFF].str, _cg_num_lookup[colour.r & 0xFF].len);
    _cg_term_buffer_command(_cg_buffer, ";", 1);
    _cg_term_buffer_command(_cg_buffer, _cg_num_lookup[colour.g & 0xFF].str, _cg_num_lookup[colour.g & 0xFF].len);
    _cg_term_buffer_command(_cg_buffer, ";", 1);
    _cg_term_buffer_command(_cg_buffer, _cg_num_lookup[colour.b & 0xFF].str, _cg_num_lookup[colour.b & 0xFF].len);
    _cg_term_buffer_command(_cg_buffer, "m", 1);
}

void _cg_term_set_background_colour(cg_rgb_t colour)
{
    _cg_term_buffer_command(_cg_buffer, "\033[48;2;", 7);
    _cg_term_buffer_command(_cg_buffer, _cg_num_lookup[colour.r & 0xFF].str, _cg_num_lookup[colour.r & 0xFF].len);
    _cg_term_buffer_command(_cg_buffer, ";", 1);
    _cg_term_buffer_command(_cg_buffer, _cg_num_lookup[colour.g & 0xFF].str, _cg_num_lookup[colour.g & 0xFF].len);
    _cg_term_buffer_command(_cg_buffer, ";", 1);
    _cg_term_buffer_command(_cg_buffer, _cg_num_lookup[colour.b & 0xFF].str, _cg_num_lookup[colour.b & 0xFF].len);
    _cg_term_buffer_command(_cg_buffer, "m", 1);
}

void _cg_term_move_to(cg_uint x, cg_uint y)
{
    cg_char buffer[20];
    snprintf(buffer, 20, "\033[%lu;%luf", y + 1, x + 1);
    _cg_term_buffer_command(_cg_buffer, buffer, 0);
}

void _cg_term_write_char(cg_char c)
{
    _cg_term_buffer_command(_cg_buffer, &c, 1);
}

void _cg_hide_cursor()
{
    _cg_term_buffer_command(_cg_buffer, "\033[?25l", 6);
}

void _cg_show_cursor()
{
    _cg_term_buffer_command(_cg_buffer, "\033[?25h", 6);
}

#if CG_PLATFORM_WINDOWS
int _cg_win_get_cursor_position(int *rows, int *cols)
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    if (h == INVALID_HANDLE_VALUE)
    {
        return -1;
    }

    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (!GetConsoleScreenBufferInfo(h, &csbi))
    {
        return -1;
    }

    // Windows is 0-based
    *rows = csbi.dwCursorPosition.Y + 1;
    *cols = csbi.dwCursorPosition.X + 1;

    return 0;
}
#endif

#if CG_PLATFORM_POSIX
int _cg_posix_get_cursor_position(int *rows, int *cols)
{
    char buf[32];
    unsigned int i = 0;
    if (write(STDOUT_FILENO, "\x1b[6n", 4) != 4)
        return -1;
    while (i < sizeof(buf) - 1)
    {
        if (read(STDIN_FILENO, &buf[i], 1) != 1)
            break;
        if (buf[i] == 'R')
            break;
        i++;
    }
    buf[i] = '\0';
    if (buf[0] != '\x1b' || buf[1] != '[')
        return -1;
    if (sscanf(&buf[2], "%d;%d", rows, cols) != 2)
        return -1;
    return 0;
}
#endif

int _cg_get_cursor_position(int *rows, int *cols)
{
#if CG_PLATFORM_WINDOWS
    return _cg_win_get_cursor_position(rows, cols);
#elif CG_PLATFORM_POSIX
    return _cg_posix_get_cursor_position(rows, cols);
#endif
}

#if CG_PLATFORM_WINDOWS
int _cg_win_get_window_size(int *rows, int *cols)
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    if (h == INVALID_HANDLE_VALUE)
    {
        return -1;
    }

    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (!GetConsoleScreenBufferInfo(h, &csbi))
    {
        return -1;
    }

    SMALL_RECT win = csbi.srWindow;

    *cols = win.Right - win.Left + 1;
    *rows = win.Bottom - win.Top + 1;

    return 0;
}
#endif

#if CG_PLATFORM_POSIX
int _cg_posix_get_window_size(int *rows, int *cols)
{
    struct winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == -1 || ws.ws_col == 0)
    {
        if (write(STDOUT_FILENO, "\x1b[999C\x1b[999B", 12) != 12)
            return -1;
        return _cg_get_cursor_position(rows, cols);
    }
    else
    {
        *cols = ws.ws_col;
        *rows = ws.ws_row;
        return 0;
    }
}
#endif

int _cg_get_window_size(int *rows, int *cols)
{
#if CG_PLATFORM_WINDOWS
    return _cg_win_get_window_size(rows, cols);
#elif CG_PLATFORM_POSIX
    return _cg_posix_get_window_size(rows, cols);
#endif
}

#if CG_PLATFORM_WINDOWS
void _cg_win_read_key()
{
    if (_cg_gfx_context == NULL)
    {
        return;
    }
    _cg_gfx_context->key_counter = 0;
    for (int i = 0; i < 128; i++)
    {
        _cg_gfx_context->keys_pressed[i].key = CG_KEY_NONE;
        _cg_gfx_context->keys_pressed[i].char_value = '\0';
    }

    DWORD events = 0;
    GetNumberOfConsoleInputEvents(_cg_gfx_context->_cg_hin, &events);

    if (events > 0)
    {
        cg_uint read_count = 0;

        while (events > 0 && read_count < 128)
        {
            INPUT_RECORD record;
            DWORD read = 0;
            ReadConsoleInput(_cg_gfx_context->_cg_hin, &record, 1, &read);
            if (read == 0)
            {
                break;
            }

            events--;
            if (record.EventType != KEY_EVENT || !record.Event.KeyEvent.bKeyDown)
            {
                continue;
            }

            cg_key_type_t key = CG_KEY_UNKNOWN;
            cg_char char_value = record.Event.KeyEvent.uChar.AsciiChar;
            WORD vk = record.Event.KeyEvent.wVirtualKeyCode;

            switch (vk)
            {
            case VK_ESCAPE:
                key = CG_KEY_ESCAPE;
                break;
            case VK_RETURN:
                key = CG_KEY_ENTER;
                break;
            case VK_UP:
                key = CG_KEY_UP;
                break;
            case VK_DOWN:
                key = CG_KEY_DOWN;
                break;
            case VK_RIGHT:
                key = CG_KEY_RIGHT;
                break;
            case VK_LEFT:
                key = CG_KEY_LEFT;
                break;
            default:
                if (char_value >= 32 && char_value <= 126)
                {
                    key = CG_KEY_ALPHANUM;
                }
                break;
            }

            _cg_gfx_context->keys_pressed[read_count].key = key;
            _cg_gfx_context->keys_pressed[read_count].char_value = char_value;
            read_count++;
        }
    }
}
#endif

#if CG_PLATFORM_POSIX
void _cg_posix_read_key()
{
    if (_cg_gfx_context == NULL)
    {
        return;
    }
    _cg_gfx_context->key_counter = 0;
    for (int i = 0; i < 128; i++)
    {
        _cg_gfx_context->keys_pressed[i].key = CG_KEY_NONE;
        _cg_gfx_context->keys_pressed[i].char_value = '\0';
    }

    int read_count = 0;
    while (read_count < 128)
    {
        char c = '\0';
        ssize_t nread = read(STDIN_FILENO, &c, 1);
        if (nread <= 0 || c == '\0')
        {
            break;
        }
        else if (c == _CG_TERM_KEY_ESCAPE)
        {
            char seq[3];
            cg_key_type_t key = CG_KEY_ESCAPE;
            cg_char char_value = c;
            if (read(STDIN_FILENO, &seq[0], 1) == 1)
            {
                if (read(STDIN_FILENO, &seq[1], 1) == 1)
                {
                    if (seq[0] == '[')
                    {
                        switch (seq[1])
                        {
                        case 'A':
                            key = CG_KEY_UP;
                            break;
                        case 'B':
                            key = CG_KEY_DOWN;
                            break;
                        case 'C':
                            key = CG_KEY_RIGHT;
                            break;
                        case 'D':
                            key = CG_KEY_LEFT;
                            break;
                        }
                    }
                }
            }
            _cg_gfx_context->keys_pressed[read_count].key = key;
            _cg_gfx_context->keys_pressed[read_count].char_value = char_value;
            read_count++;
        }
        else
        {
            if (c >= 32 && c <= 126)
            {
                _cg_gfx_context->keys_pressed[read_count].key = CG_KEY_ALPHANUM;
            }
            else
            {
                _cg_gfx_context->keys_pressed[read_count].key = CG_KEY_UNKNOWN;
            }
            _cg_gfx_context->keys_pressed[read_count].char_value = c;
            read_count++;
        }
    }
}
#endif

void _cg_read_key()
{
#if CG_PLATFORM_WINDOWS
    _cg_win_read_key();
#elif CG_PLATFORM_POSIX
    _cg_posix_read_key();
#endif
}

// canvas functions

void cg_create_canvas(cg_uint w, cg_uint h)
{
    if (canvas_current != NULL)
    {
        cg_dispose_canvas(canvas_current);
    }
    canvas_current = cg_make_canvas(w, h);
    if (canvas_previous != NULL)
    {
        cg_dispose_canvas(canvas_previous);
    }
    canvas_previous = cg_make_canvas(w, h);

    width = w;
    height = h;
}

void cg_swap_canvas()
{
    cg_canvas_t *temp = canvas_current;
    canvas_current = canvas_previous;
    canvas_previous = temp;
}

void cg_background(cg_rgb_t col)
{
    background_colour = col;
    for (cg_uint x = 0; x < canvas_current->width; x++)
    {
        for (cg_uint y = 0; y < canvas_current->height; y++)
        {
            cg_point_char(x, y, background_char);
        }
    }
}

void cg_stroke(cg_rgb_t col)
{
    stroke_colour = col;
}

void cg_fill(cg_rgb_t col)
{
    fill_colour = col;
}

void cg_set_colour(cg_rgb_t col)
{
    cg_stroke(col);
    cg_fill(col);
}

void cg_show_canvas()
{
    _cg_hide_cursor();

    cg_rgb_t current_bg = {300, 300, 300};
    cg_rgb_t current_fg = {300, 300, 300};

    cg_uint cursor_x, cursor_y;
    bool cursor_valid;

    if (canvas_current != NULL)
    {
        cursor_x = 0;
        cursor_y = 0;
        _cg_term_move_to(cursor_x, cursor_y);
        cursor_valid = true;

        for (cg_uint i = 0; i < canvas_current->height; i++)
        {
            for (cg_uint j = 0; j < canvas_current->width; j++)
            {
                cg_cell_t *current_cell = cg_get_cell(canvas_current, j, i);

#ifdef __CYGWIN__

                cg_cell_t *previous_cell = cg_get_cell(canvas_previous, j, i);
                if (cg_compare_cells(current_cell, previous_cell) == 0)
                {
                    cursor_valid = false;
                    continue;
                }

#endif

#if CG_PLATFORM_WINDOWS
                cg_cell_t *previous_cell = cg_get_cell(canvas_previous, j, i);
                if (cg_compare_cells(current_cell, previous_cell) == 0)
                {
                    cursor_valid = false;
                    continue;
                }
#endif

                // printf("Cells not equal at [%lu, %lu]\n", j, i);

                // cg_no_loop();

                // get the cell colours
                cg_rgb_t cell_fg = cg_get_cell_fg(current_cell);
                cg_rgb_t cell_bg = cg_get_cell_bg(current_cell);
                // get the cell character
                cg_char c = cg_get_cell_char(current_cell);

                // move to the cell position if cursor not valid
                if (!cursor_valid)
                {
                    cursor_x = j;
                    cursor_y = i;
                    cursor_valid = true;
                    _cg_term_move_to(cursor_x, cursor_y);
                }

                // set the colours
                if (cg_compare_colour(cell_fg, current_fg) != 0)
                {
                    _cg_term_set_foreground_colour(cell_fg);
                    current_fg = cell_fg;
                }
                if (cg_compare_colour(cell_bg, current_bg) != 0)
                {
                    _cg_term_set_background_colour(cell_bg);
                    current_bg = cell_bg;
                }

                // write the character
                _cg_term_write_char(c);
            }
        }
    }

    _cg_term_flush_command_buffer(_cg_buffer);

    _cg_show_cursor();
}

void cg_clear_canvas()
{
    cg_background(default_bg_colour);
}

void _cg_point_impl(cg_uint x1, cg_uint y1, const cg_char *c)
{
    if (canvas_current == NULL)
    {
        return;
    }
    if (x1 >= canvas_current->width || y1 >= canvas_current->height || x1 < 0 || y1 < 0)
    {
        return;
    }
    cg_cell_t *cell = cg_get_cell(canvas_current, x1, y1);
    cg_char ch = (c != NULL) ? *c : draw_char;
    cg_set_cell_char(cell, ch);
    cg_set_cell_bg(cell, background_colour);
    cg_set_cell_fg(cell, stroke_colour);
    // printf("\033[%lu;%luf", y1, x1);
    // printf("%c", ch);
}

void cg_point(cg_uint x1, cg_uint y1)
{
    _cg_point_impl(x1, y1, NULL);
}

void cg_point_char(cg_uint x1, cg_uint y1, cg_char c)
{
    _cg_point_impl(x1, y1, &c);
}

void cg_set_draw_char(cg_char c)
{
    draw_char = c;
}

cg_char cg_get_draw_char()
{
    return draw_char;
}

void cg_line(cg_uint x1, cg_uint y1, cg_uint x2, cg_uint y2)
{
    // use bresenham's algorithm to draw the line
    // will have to use integer values to ensure
    // negative gradients are handled correctly
    int dx = abs((int)x2 - (int)x1);
    int sx = x1 < x2 ? 1 : -1;

    int dy = -abs((int)y2 - (int)y1);
    int sy = y1 < y2 ? 1 : -1;

    int error = dx + dy;

    for (;;)
    {
        cg_point(x1, y1);

        if (x1 == x2 && y1 == y2)
            break;

        int e2 = 2 * error;

        if (e2 >= dy)
        {
            error += dy;
            x1 += sx;
        }

        if (e2 <= dx)
        {
            error += dx;
            y1 += sy;
        }
    }
}

void cg_rect(cg_uint x1, cg_uint y1, cg_uint width, cg_uint height)
{
    x1 = cg_clamp(x1, 0, canvas_current->width - 1);
    y1 = cg_clamp(y1, 0, canvas_current->height - 1);
    width = cg_clamp(width, 0, canvas_current->width - x1);
    height = cg_clamp(height, 0, canvas_current->height - y1);

    cg_line(x1, y1, x1 + width, y1);
    cg_line(x1 + width, y1, x1 + width, y1 + height);
    cg_line(x1 + width, y1 + height, x1, y1 + height);
    cg_line(x1, y1, x1, y1 + height);
}

void cg_text(cg_char *t, cg_uint x, cg_uint y)
{
    cg_uint len = strlen(t);
    if (len > 0)
    {
        for (cg_uint i = 0; i < len; i++)
        {
            _cg_point_impl(x + i, y, &t[i]);
        }
    }
}

cg_keyboard_input_t cg_get_key_pressed()
{
    // get key at the key counter
    if (_cg_gfx_context->key_counter < 128)
    {
        cg_keyboard_input_t inp = _cg_gfx_context->keys_pressed[_cg_gfx_context->key_counter];
        _cg_gfx_context->key_counter++;
        return inp;
    }

    // return a key with none value
    return (cg_keyboard_input_t){CG_KEY_NONE, '\0'};
}

int cg_is_key_pressed(cg_key_type_t key)
{
    if (_cg_gfx_context == NULL)
    {
        return 0;
    }
    cg_uint count = 0;
    while (count < 128)
    {
        cg_keyboard_input_t inp = _cg_gfx_context->keys_pressed[count];
        if (inp.key == CG_KEY_NONE)
        {
            break;
        }
        if (inp.key == key)
        {
            return 1;
        }
        count++;
    }
    return 0;
}

void _cg_clock_get_time(struct timespec *t)
{
#if CG_PLATFORM_WINDOWS
    _cg_win_clock_gettime(t);
#elif CG_PLATFORM_POSIX
    clock_gettime(CLOCK_MONOTONIC, t);
#endif
}

void _cg_init_num_lookup()
{
    for (int i = 0; i < 256; i++)
    {
        _cg_num_lookup[i].len = sprintf(_cg_num_lookup[i].str, "%d", i);
    }
}

int cg_create_graphics(cg_uint w, cg_uint h)
{
    // initialize number to string lookup table
    _cg_init_num_lookup();

    // allocate the graphics context
    _cg_gfx_context = (_cg_graphics_context_t *)_CG_CALLOC(1, sizeof(_cg_graphics_context_t));

    if (_cg_gfx_context == NULL)
    {
        printf("FATAL Error: Unable to allocate graphics context.\n");
        return -1;
    }

#if CG_PLATFORM_WINDOWS
    // if windows init time
    _cg_win_time_init();
#endif

    _cg_clock_get_time(&(_cg_gfx_context->start_time));
    _cg_gfx_context->prev_time = _cg_gfx_context->start_time;
    _cg_gfx_context->current_time = _cg_gfx_context->start_time;
    _cg_gfx_context->should_exit = 0;

    _cg_gfx_context->delta_time_ideal = 1000000 / _fps; // in microseconds

    // init random numbers
    srand(time(NULL));

    // create the command buffer
    if (_cg_term_create_command_buffer(&_cg_buffer) == -1)
    {
        printf("FATAL Error: Unable to create command buffer.\n");
        return -1;
    }

    // enable raw mode for terminal
    _cg_term_enable_raw_mode();

    // get the window size
    int rows, cols;
    if (w == 0 || h == 0)
    {
        if (_cg_get_window_size(&rows, &cols) == -1)
        {
            printf("FATAL Error: Unable to get window size.\n");
            return -1;
        }
    }
    else
    {
        rows = h;
        cols = w;
    }

    // init locale for terminal, and wide output
    setlocale(LC_ALL, "");
    // fwide(stdout, 1);

    // if there is no canvas created, create a default one
    if (canvas_current == NULL)
    {
        cg_create_canvas(cols, rows);

        cg_background(default_bg_colour);
        cg_set_colour(default_fg_colour);

        // swap out the current canvas,
        // make the current canvas dirty with a foreground colour so that
        // it will not match with the previous canvas in the draw call
        // then draw the initial canvas
        cg_swap_canvas();
        cg_background(default_fg_colour);
        cg_swap_canvas();

        // now draw the canvas
        cg_show_canvas();

        // swap out the current canvas, and set the default background and foreground
        // to restore the initial state in both back and front canvas
        cg_swap_canvas();
        cg_background(default_bg_colour);
        cg_set_colour(default_fg_colour);
    }

    // set default background and forground
    _cg_term_reset();
    _cg_term_set_foreground_colour(default_fg_colour);

    cg_cls();
    cg_home();

    return 0;
}

int cg_create_graphics_fullscreen()
{
    return cg_create_graphics(0, 0);
}

void cg_begin_draw()
{
    _cg_gfx_context->dt = _diff_time_micros(_cg_gfx_context->current_time, _cg_gfx_context->prev_time);

    _cg_read_key();

    // if the key pressed is ESC, then return -1 to exit
    if (cg_is_key_pressed(CG_KEY_ESCAPE))
    {
        cg_exit_graphics();
    }
}

void cg_end_draw()
{
    // DEBUG code to show the key pressed
    // int key_count = 0;
    // cg_keyboard_input_t inp;
    // cg_string key_str = cg_make_string(100);
    // while(inp = cg_get_key_pressed(), inp.key != CG_KEY_NONE)
    // {
    //     key_count++;
    //     snprintf(key_str, 100, "Key Pressed %d, %c", inp.key, inp.char_value);
    //     cg_text(key_str, 0, key_count);
    // }

    // show the canvas
    cg_show_canvas();

    // how much time spent
    _cg_clock_get_time(&(_cg_gfx_context->after_draw_time));
    cg_uint dt_done = _diff_time_micros(_cg_gfx_context->after_draw_time, _cg_gfx_context->current_time);
    // printf("Delta ideal %lu, Delta done %lu\n", delta_time_ideal, dt_done);
    if (_cg_gfx_context->delta_time_ideal > dt_done)
    {
        struct timespec dt_diff, dt_diff_rem;
        dt_diff.tv_sec = 0;
        dt_diff.tv_nsec = (_cg_gfx_context->delta_time_ideal - dt_done) * 1000;
        // sleep for the difference
        //  printf("sleep for -> [%ld]nanos\n", dt_diff.tv_nsec);
#if CG_PLATFORM_WINDOWS
        _cg_win_nanosleep(&dt_diff, &dt_diff_rem);
#elif CG_PLATFORM_POSIX
        nanosleep(&dt_diff, &dt_diff_rem);
#endif
    }

    _cg_gfx_context->prev_time = _cg_gfx_context->current_time;
    _cg_clock_get_time(&(_cg_gfx_context->current_time));
    // dt_done = _diff_time_micros(current_time, prev_time);
    // printf("After sleep: Delta ideal %lu, Delta done %lu\n", delta_time_ideal, dt_done);

    // swap canvas
    cg_swap_canvas();

    // flush the command buffer
    _cg_term_flush_command_buffer(_cg_buffer);
}

void cg_destroy_graphics()
{
    if (_cg_buffer != NULL)
    {
        // flush and dispose the command buffer before freeing context
        _cg_term_flush_command_buffer(_cg_buffer);
        _cg_term_dispose_command_buffer(_cg_buffer);
        _cg_buffer = NULL;
    }

    if (canvas_current != NULL)
    {
        cg_dispose_canvas(canvas_current);
        canvas_current = NULL;
    }

    if (canvas_previous != NULL)
    {
        cg_dispose_canvas(canvas_previous);
        canvas_previous = NULL;
    }

    // free the graphics context
    if (_cg_gfx_context != NULL)
    {
        _CG_FREE(_cg_gfx_context);
        _cg_gfx_context = NULL;
    }
}

void cg_exit_graphics()
{
    _cg_gfx_context->should_exit = 1;
}

int cg_should_exit()
{
    if (_cg_gfx_context == NULL)
    {
        return 1;
    }
    return _cg_gfx_context->should_exit;
}

cg_uint cg_get_deltatime_micros()
{
    return _cg_gfx_context->dt;
}

cg_uint cg_get_deltatime_millis()
{
    return _cg_gfx_context->dt / 1000;
}

#endif // CONGFX_IMPLEMENTATION

#endif //__CONGFX_H__
