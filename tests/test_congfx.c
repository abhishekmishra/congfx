#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <cmocka.h>

#define CONGFX_IMPLEMENTATION
#include "congfx.h"

#if CG_PLATFORM_POSIX
static void write_pipe_and_read_keys(const char *data, size_t len)
{
    int pipefd[2];
    int saved_stdin;
    int flags;
    ssize_t written;

    assert_int_equal(pipe(pipefd), 0);

    flags = fcntl(pipefd[0], F_GETFL, 0);
    assert_true(flags != -1);
    assert_int_equal(fcntl(pipefd[0], F_SETFL, flags | O_NONBLOCK), 0);

    written = write(pipefd[1], data, len);
    close(pipefd[1]);
    assert_int_equal((size_t)written, len);

    saved_stdin = dup(STDIN_FILENO);
    assert_true(saved_stdin != -1);
    assert_true(dup2(pipefd[0], STDIN_FILENO) != -1);
    close(pipefd[0]);

    _cg_posix_read_key();

    dup2(saved_stdin, STDIN_FILENO);
    close(saved_stdin);
}

static void test_posix_read_key_overflow_bounds(void **state)
{
    (void)state;
    char input[256];
    memset(input, 'a', sizeof(input));

    _cg_gfx_context = (_cg_graphics_context_t *)_CG_CALLOC(1, sizeof(_cg_graphics_context_t));
    assert_non_null(_cg_gfx_context);
    _cg_gfx_context->should_exit = 42;

    write_pipe_and_read_keys(input, sizeof(input));

    /* Verify fields after keys_pressed[128] were not corrupted */
    assert_int_equal(_cg_gfx_context->should_exit, 42);

    for (int i = 0; i < 128; i++)
    {
        cg_keyboard_input_t inp = cg_get_key_pressed();
        assert_int_equal(inp.key, CG_KEY_ALPHANUM);
        assert_int_equal(inp.char_value, 'a');
    }

    cg_keyboard_input_t end_inp = cg_get_key_pressed();
    assert_int_equal(end_inp.key, CG_KEY_NONE);
    assert_int_equal(end_inp.char_value, '\0');

    cg_destroy_graphics();
}

static void test_posix_read_key_escape_sequences(void **state)
{
    (void)state;
    const char seq[] = "\x1b[A\x1b[B\x1b[C\x1b[D\x1b";

    _cg_gfx_context = (_cg_graphics_context_t *)_CG_CALLOC(1, sizeof(_cg_graphics_context_t));
    assert_non_null(_cg_gfx_context);

    write_pipe_and_read_keys(seq, sizeof(seq) - 1);

    assert_int_equal(cg_get_key_pressed().key, CG_KEY_UP);
    assert_int_equal(cg_get_key_pressed().key, CG_KEY_DOWN);
    assert_int_equal(cg_get_key_pressed().key, CG_KEY_RIGHT);
    assert_int_equal(cg_get_key_pressed().key, CG_KEY_LEFT);
    assert_int_equal(cg_get_key_pressed().key, CG_KEY_ESCAPE);
    assert_int_equal(cg_get_key_pressed().key, CG_KEY_NONE);

    cg_destroy_graphics();
}
#endif

static void test_canvas_create_and_dispose(void **state)
{
    (void)state;

    cg_create_canvas(80, 24);
    assert_non_null(canvas_current);
    assert_non_null(canvas_previous);
    assert_int_equal(canvas_current->width, 80);
    assert_int_equal(canvas_current->height, 24);

    cg_cell_t *first = cg_get_cell(canvas_current, 0, 0);
    cg_cell_t *last = cg_get_cell(canvas_current, 79, 23);
    assert_non_null(first);
    assert_non_null(last);
    assert_int_equal(cg_get_cell_char(first), _CG_DEFAULT_BACKGROUND_CHAR);
    assert_int_equal(cg_get_cell_char(last), _CG_DEFAULT_BACKGROUND_CHAR);
    assert_int_equal(cg_compare_colour(cg_get_cell_bg(first), default_bg_colour), 0);
    assert_int_equal(cg_compare_colour(cg_get_cell_fg(last), default_fg_colour), 0);

    cg_destroy_graphics();
    assert_null(canvas_current);
    assert_null(canvas_previous);
}

static void test_destroy_graphics_teardown_and_idempotency(void **state)
{
    (void)state;

    _cg_gfx_context = (_cg_graphics_context_t *)_CG_CALLOC(1, sizeof(_cg_graphics_context_t));
    assert_non_null(_cg_gfx_context);
    assert_int_equal(_cg_term_create_command_buffer(&_cg_buffer), 0);
    assert_non_null(_cg_buffer);
    cg_create_canvas(10, 5);
    assert_non_null(canvas_current);
    assert_non_null(canvas_previous);

    cg_destroy_graphics();

    assert_null(_cg_gfx_context);
    assert_null(_cg_buffer);
    assert_null(canvas_current);
    assert_null(canvas_previous);
    assert_int_equal(cg_should_exit(), 1);

    /* Calling destroy again must be safe and idempotent */
    cg_destroy_graphics();
    assert_null(_cg_gfx_context);
    assert_null(_cg_buffer);
    assert_null(canvas_current);
    assert_null(canvas_previous);
}

int main(void)
{
    const struct CMUnitTest tests[] = {
#if CG_PLATFORM_POSIX
        cmocka_unit_test(test_posix_read_key_overflow_bounds),
        cmocka_unit_test(test_posix_read_key_escape_sequences),
#endif
        cmocka_unit_test(test_canvas_create_and_dispose),
        cmocka_unit_test(test_destroy_graphics_teardown_and_idempotency),
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}
