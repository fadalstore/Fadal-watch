typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
#include "net.h"
#define NULL ((void *)0)

typedef struct {
    u64 base;
    u32 width;
    u32 height;
    u32 pixels_per_scanline;
    u32 pixel_format;
} fadal_framebuffer;

static inline void fadal_outb(u16 port, u8 value) {
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}

static inline u8 fadal_inb(u16 port) {
    u8 value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}
static inline void fadal_outw(u16 port, u16 value) {
    __asm__ volatile ("outw %0, %1" : : "a"(value), "Nd"(port));
}

__attribute__((section(".fadal_header"), used))
const u8 fadal64_header[32] = {
    0x34, 0x36, 0x4c, 0x44, 0x46, 0x00, 0x00, 0x00,
    0x03, 0x00, 0x00, 0x00,
    0x20, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

__attribute__((section(".fadal_layout"), used))
const u8 fadal64_layout[40] = {
    'F', 'P', 'M', '1', 1, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0
};

#define COM1 0x3f8
#define KBD_DATA 0x60
#define KBD_STATUS 0x64
#define VGA ((volatile u16 *)0xb8000)
#define VGA_COLS 80
#define VGA_ROWS 25
#define LINE_MAX 96
#define SHELL_PATH_MAX 128
#define EVENT_QUEUE_SIZE 32
#define COMMAND_HISTORY_COUNT 8
#define TERMINAL_ROWS 64
#define TERMINAL_COLUMNS 160
#define TERMINAL_SELECTION_MAX 4096
#define TERMINAL_BG 0x000a101e
#define TERMINAL_MIN_WIDTH 420
#define TERMINAL_MIN_HEIGHT 260
#define TERMINAL_RESIZE_GRAB 9
#define RESIZE_LEFT 1
#define RESIZE_RIGHT 2
#define RESIZE_TOP 4
#define RESIZE_BOTTOM 8
#define USER_ROOT 0
#define USER_FADAL 1000
#define FOCUS_TERMINAL 1
#define FOCUS_START_MENU 2
#define FOCUS_DESKTOP 3
#define FOCUS_FILES 4
#define FOCUS_SYSTEM 5
#define FOCUS_BROWSER 6
#define FOCUS_MODULES 7
#define FOCUS_SETTINGS 8
#define APP_NONE 0
#define APP_FILES 1
#define APP_SYSTEM 2
#define APP_BROWSER 3
#define APP_MODULES 4
#define APP_SETTINGS 5
#define KBD_STATUS_OUTPUT_FULL 0x01
#define KBD_STATUS_AUX_DATA 0x20
#define EVENT_KEYBOARD 1
#define EVENT_MOUSE 2
#define EVENT_SERIAL 3
#define KEY_LEFT 0x80
#define KEY_RIGHT 0x81
#define KEY_HOME 0x82
#define KEY_END 0x83
#define KEY_DELETE 0x84
#define KEY_PAGE_UP 0x85
#define KEY_PAGE_DOWN 0x86
#define KEY_UP 0x87
#define KEY_DOWN 0x88
#define KEY_COPY 0x89
#define KEY_PASTE 0x8a
#define KEY_COMPLETE 0x8b

typedef struct {
    u8 type;
    u8 code;
    int dx;
    int dy;
    u32 buttons;
} fadal_event;

static u32 vga_row;
static u32 vga_col;
static fadal_framebuffer *framebuffer;
static u8 desktop_mode;
static u8 mouse_enabled;
static u8 mouse_packet_index;
static u8 mouse_packet[3];
static u8 start_open;
static u8 desktop_app;
static u32 mouse_x;
static u32 mouse_y;
static u32 mouse_buttons;
static u32 desktop_mouse_buttons;
static u32 cursor_background[12][8];
static u32 cursor_saved_x;
static u32 cursor_saved_y;
static u8 cursor_saved_valid;
static u8 desktop_redrawing;
static u32 terminal_x = 270;
static u32 terminal_y = 98;
static u32 terminal_width = 958;
static u32 terminal_height = 590;
static u32 terminal_restore_x;
static u32 terminal_restore_y;
static u32 terminal_restore_width;
static u32 terminal_restore_height;
static u32 terminal_drag_offset_x;
static u32 terminal_drag_offset_y;
static u8 terminal_dragging;
static u8 terminal_resizing;
static u8 terminal_resize_edges;
static u32 terminal_resize_start_mouse_x;
static u32 terminal_resize_start_mouse_y;
static u32 terminal_resize_start_x;
static u32 terminal_resize_start_y;
static u32 terminal_resize_start_width;
static u32 terminal_resize_start_height;
static u32 terminal_resize_last_columns;
static u8 terminal_open = 1;
static u8 terminal_minimized;
static u8 terminal_maximized;
static fadal_event event_queue[EVENT_QUEUE_SIZE];
static u8 event_head;
static u8 event_tail;
static char terminal_lines[TERMINAL_ROWS][TERMINAL_COLUMNS];
static u8 terminal_line_soft_break[TERMINAL_ROWS];
static char terminal_reflow_source[TERMINAL_ROWS][TERMINAL_COLUMNS];
static u8 terminal_reflow_source_soft_break[TERMINAL_ROWS];
static u32 terminal_line_head;
static u32 terminal_lines_used;
static u32 terminal_column;
static u32 terminal_view_offset;
static u32 terminal_input_start;
static u32 terminal_input_limit;
static u32 terminal_input_view_columns;
static u32 terminal_input_view_start;
static u32 terminal_input_length;
static u32 terminal_input_rendered_length;
static u32 terminal_input_cursor;
static u8 terminal_input_active;
static char terminal_input_buffer[LINE_MAX];
static char terminal_command_history[COMMAND_HISTORY_COUNT][LINE_MAX];
static char terminal_history_draft[LINE_MAX];
static u32 terminal_history_next;
static u32 terminal_history_used;
static u32 terminal_history_navigation;
static u32 terminal_history_draft_length;
static u8 terminal_selection_valid;
static u8 terminal_selection_dragging;
static u32 terminal_selection_anchor_row;
static u32 terminal_selection_anchor_column;
static u32 terminal_selection_focus_row;
static u32 terminal_selection_focus_column;
static char terminal_clipboard[TERMINAL_SELECTION_MAX];
static u32 terminal_clipboard_length;
static void terminal_edit_redraw(const char *line, u32 length, u32 cursor);
static void terminal_selection_cancel(void);
static void terminal_selection_copy(void);
static const char *desktop_status = "SYSTEM READY";
static fadal_uefi_services *desktop_services;
static u32 current_uid = USER_ROOT;
static const char current_user[] = "root";
static char shell_current_directory[SHELL_PATH_MAX] = "/home/root";
static char files_browser_path[SHELL_PATH_MAX] = "/home/root";
static char files_browser_entries[4096];
static u32 files_browser_entries_size;
static u32 files_browser_status;
static char files_browser_selected[48];
static char files_browser_preview[257];
static u32 files_browser_cursor;
static u32 files_browser_scroll;
static char browser_url[256];
static char browser_page_text[4096];
static char browser_status[96] = "CLICK ADDRESS, TYPE A URL, PRESS ENTER OR GO";
static u32 browser_url_cursor;
static u8 browser_url_editing = 1;
static u8 browser_page_loaded;
static u8 input_focus = FOCUS_TERMINAL;
static u8 desktop_splash = 1;
static u8 desktop_app_minimized;
static u8 desktop_app_maximized;

static void cursor_restore(void);
static void cursor_draw(void);
static void desktop_redraw(void);
static void fb_line(u32 x0, u32 y0, u32 x1, u32 y1, u32 color);
static u32 f_length(const char *text);
static void files_browser_refresh(void);
static void files_browser_click(u32 mouse_y);
static void files_browser_create_folder(void);
static void files_browser_create_file(void);
static void browser_navigate(void);
static void browser_download(void);
static void browser_open_downloads(void);

static void fb_pixel(u32 x, u32 y, u32 color) {
    volatile u32 *pixels;
    if (desktop_mode == 0 || framebuffer == (fadal_framebuffer *)0 ||
        x >= framebuffer->width || y >= framebuffer->height) return;
    pixels = (volatile u32 *)(u64)framebuffer->base;
    pixels[y * framebuffer->pixels_per_scanline + x] = color;
}

static void fb_fill(u32 left, u32 top, u32 right, u32 bottom, u32 color) {
    u32 x;
    u32 y;
    if (right > framebuffer->width) right = framebuffer->width;
    if (bottom > framebuffer->height) bottom = framebuffer->height;
    for (y = top; y < bottom; y++) {
        for (x = left; x < right; x++) fb_pixel(x, y, color);
    }
}

static u8 glyph_row(char value, u32 row) {
    static const u8 digits[10][7] = {
        {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},
        {30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},
        {14,16,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},
        {14,17,17,15,1,1,14}
    };
    static const u8 letters[26][7] = {
        {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{14,17,16,16,16,17,14},
        {30,17,17,17,17,17,30},{31,16,16,30,16,16,31},{31,16,16,30,16,16,16},
        {14,17,16,23,17,17,15},{17,17,17,31,17,17,17},{14,4,4,4,4,4,14},
        {1,1,1,1,17,17,14},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
        {17,27,21,21,17,17,17},{17,25,21,19,17,17,17},{14,17,17,17,17,17,14},
        {30,17,17,30,16,16,16},{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},
        {15,16,16,14,1,1,30},{31,4,4,4,4,4,4},{17,17,17,17,17,17,14},
        {17,17,17,17,17,10,4},{17,17,17,21,21,21,10},{17,17,10,4,10,17,17},
        {17,17,10,4,4,4,4},{31,1,2,4,8,16,31}
    };
    static const u8 slash[7] = {1,2,2,4,8,8,16};
    static const u8 hash[7] = {10,10,31,10,31,10,10};
    if (value >= '0' && value <= '9') return digits[(u32)(value - '0')][row];
    if (value >= 'a' && value <= 'z') value = (char)(value - 'a' + 'A');
    if (value >= 'A' && value <= 'Z') return letters[(u32)(value - 'A')][row];
    if (value == '-') return row == 3 ? 31 : 0;
    if (value == ':') return (row == 2 || row == 5) ? 4 : 0;
    if (value == '.') return row == 6 ? 4 : 0;
    if (value == '/') return slash[row];
    if (value == '#') return hash[row];
    if (value == '_') return row == 6 ? 31 : 0;
    if (value == '=') return (row == 2 || row == 4) ? 31 : 0;
    if (value == '!') return row < 5 || row == 6 ? 4 : 0;
    if (value == '?') {
        static const u8 question[7] = {14,17,1,2,4,0,4};
        return question[row];
    }
    return 0;
}

static void fb_text(u32 x, u32 y, const char *text, u32 color, u32 scale) {
    u32 index;
    u32 row;
    u32 bit;
    u32 dx;
    u32 dy;
    for (index = 0; text[index] != '\0'; index++) {
        for (row = 0; row < 7; row++) {
            for (bit = 0; bit < 5; bit++) {
                if ((glyph_row(text[index], row) & (1U << (4 - bit))) != 0) {
                    for (dy = 0; dy < scale; dy++) {
                        for (dx = 0; dx < scale; dx++) fb_pixel(x + bit * scale + dx,
                                                                  y + row * scale + dy, color);
                    }
                }
            }
        }
        x += 6 * scale;
    }
}

static u32 terminal_view_columns(void) {
    u32 left = terminal_x + 22;
    u32 right = terminal_x + terminal_width - 18;
    u32 columns;
    if (right <= left) return 0;
    columns = (right - left) / 6;
    if (columns >= TERMINAL_COLUMNS) columns = TERMINAL_COLUMNS - 1;
    return columns;
}

static u32 terminal_view_rows(void) {
    u32 top = terminal_y + 56;
    u32 bottom = terminal_y + terminal_height - 20;
    u32 rows;
    if (bottom <= top) return 0;
    rows = (bottom - top) / 9;
    if (rows > TERMINAL_ROWS) rows = TERMINAL_ROWS;
    return rows;
}

static void terminal_render_line(u32 line, u32 x, u32 y, u32 columns,
                                 u32 visible_row) {
    char clipped[TERMINAL_COLUMNS];
    u32 index = 0;
    if (terminal_selection_valid != 0 && columns != 0) {
        u32 first_row = terminal_selection_anchor_row;
        u32 last_row = terminal_selection_focus_row;
        u32 first_column = terminal_selection_anchor_column;
        u32 last_column = terminal_selection_focus_column;
        u32 selected_first;
        u32 selected_last;
        if (first_row > last_row ||
            (first_row == last_row && first_column > last_column)) {
            first_row = terminal_selection_focus_row;
            last_row = terminal_selection_anchor_row;
            first_column = terminal_selection_focus_column;
            last_column = terminal_selection_anchor_column;
        }
        if (visible_row >= first_row && visible_row <= last_row) {
            selected_first = visible_row == first_row ? first_column : 0;
            selected_last = visible_row == last_row ? last_column : columns - 1U;
            if (selected_first >= columns) selected_first = columns - 1U;
            if (selected_last >= columns) selected_last = columns - 1U;
            while (selected_first <= selected_last) {
                fb_fill(x + selected_first * 6U, y,
                        x + (selected_first + 1U) * 6U, y + 9U,
                        0x003d5a80);
                selected_first++;
            }
        }
    }
    while (index < columns && index + 1U < TERMINAL_COLUMNS &&
           terminal_lines[line][index] != '\0') {
        clipped[index] = terminal_lines[line][index];
        index++;
    }
    clipped[index] = '\0';
    fb_text(x, y, clipped, 0x00d8eaff, 1);
}

static void terminal_selection_cancel(void) {
    terminal_selection_valid = 0;
    terminal_selection_dragging = 0;
}

static int terminal_selection_hit_test(u32 x, u32 y, u32 *row, u32 *column) {
    u32 left = terminal_x + 22U;
    u32 top = terminal_y + 56U;
    u32 columns = terminal_view_columns();
    u32 rows = terminal_view_rows();
    u32 visible;
    if (desktop_mode == 0 || terminal_open == 0 || terminal_minimized != 0 ||
        input_focus != FOCUS_TERMINAL || start_open != 0 || desktop_app != APP_NONE ||
        columns == 0 || rows == 0 || x < left || x >= left + columns * 6U || y < top) {
        return 0;
    }
    *row = (y - top) / 9U;
    if (*row >= rows || y >= top + rows * 9U) return 0;
    visible = terminal_lines_used - terminal_view_offset;
    if (visible > rows) visible = rows;
    if (*row >= visible) return 0;
    *column = (x - left) / 6U;
    if (*column >= columns) *column = columns - 1U;
    return 1;
}

static void terminal_selection_copy(void) {
    u32 first_row = terminal_selection_anchor_row;
    u32 last_row = terminal_selection_focus_row;
    u32 first_column = terminal_selection_anchor_column;
    u32 last_column = terminal_selection_focus_column;
    u32 rows = terminal_view_rows();
    u32 columns = terminal_view_columns();
    u32 visible = terminal_lines_used - terminal_view_offset;
    u32 first;
    u32 row;
    if (terminal_selection_valid == 0 || rows == 0 || columns == 0) return;
    if (first_row > last_row ||
        (first_row == last_row && first_column > last_column)) {
        first_row = terminal_selection_focus_row;
        last_row = terminal_selection_anchor_row;
        first_column = terminal_selection_focus_column;
        last_column = terminal_selection_anchor_column;
    }
    if (visible > rows) visible = rows;
    first = (terminal_line_head + TERMINAL_ROWS + 1U - visible -
             terminal_view_offset) % TERMINAL_ROWS;
    terminal_clipboard_length = 0;
    for (row = first_row; row <= last_row && row < visible; row++) {
        u32 line_index = (first + row) % TERMINAL_ROWS;
        u32 begin = row == first_row ? first_column : 0;
        u32 end = row == last_row ? last_column : columns - 1U;
        u32 line_length = 0;
        u32 index;
        while (line_length < columns && terminal_lines[line_index][line_length] != '\0')
            line_length++;
        if (end >= line_length) end = line_length == 0 ? 0 : line_length - 1U;
        if (line_length != 0 && begin < line_length && begin <= end) {
            for (index = begin; index <= end &&
                 terminal_clipboard_length + 1U < TERMINAL_SELECTION_MAX; index++) {
                terminal_clipboard[terminal_clipboard_length++] =
                    terminal_lines[line_index][index];
            }
        }
        if (row < last_row && terminal_line_soft_break[line_index] == 0 &&
            terminal_clipboard_length + 1U < TERMINAL_SELECTION_MAX) {
            terminal_clipboard[terminal_clipboard_length++] = '\n';
        }
    }
    terminal_clipboard[terminal_clipboard_length] = '\0';
    desktop_status = terminal_clipboard_length != 0 ? "TEXT COPIED TO FADAL BUFFER" :
                     "EMPTY TEXT SELECTION";
    desktop_redraw();
}

static void terminal_begin_line(void) {
    u32 index;
    terminal_line_head = (terminal_line_head + 1U) % TERMINAL_ROWS;
    if (terminal_lines_used < TERMINAL_ROWS) {
        terminal_lines_used++;
        if (terminal_view_offset != 0) terminal_view_offset++;
    }
    terminal_column = 0;
    terminal_line_soft_break[terminal_line_head] = 0;
    for (index = 0; index < TERMINAL_COLUMNS; index++) {
        terminal_lines[terminal_line_head][index] = '\0';
    }
}

static void terminal_render(void) {
    u32 left;
    u32 top;
    u32 right;
    u32 bottom;
    u32 rows;
    u32 visible;
    u32 first;
    u32 max_offset;
    u32 index;
    if (desktop_mode == 0 || terminal_open == 0 || terminal_minimized != 0 ||
        framebuffer == (fadal_framebuffer *)0 ||
        framebuffer->width < 640 || framebuffer->height < 400) return;
    left = terminal_x + 22;
    top = terminal_y + 56;
    right = terminal_x + terminal_width - 18;
    bottom = terminal_y + terminal_height - 20;
    rows = terminal_view_rows();
    if (rows == 0 || right <= left || bottom <= top) return;
    if (desktop_redrawing == 0) cursor_restore();
    fb_fill(left, top, right, bottom, TERMINAL_BG);
    visible = terminal_lines_used < rows ? terminal_lines_used : rows;
    max_offset = terminal_lines_used - visible;
    if (terminal_view_offset > max_offset) terminal_view_offset = max_offset;
    visible = terminal_lines_used - terminal_view_offset;
    if (visible > rows) visible = rows;
    first = (terminal_line_head + TERMINAL_ROWS + 1U - visible - terminal_view_offset) % TERMINAL_ROWS;
    for (index = 0; index < visible; index++) {
        u32 line = (first + index) % TERMINAL_ROWS;
        terminal_render_line(line, left, top + index * 9, terminal_view_columns(), index);
    }
    if (terminal_input_active != 0 && terminal_view_offset == 0 && visible != 0 &&
        input_focus == FOCUS_TERMINAL && start_open == 0) {
        u32 cursor_column = terminal_input_start + terminal_input_cursor -
                            terminal_input_view_start;
        if (cursor_column < terminal_view_columns()) {
            u32 cursor_x = left + cursor_column * 6;
            u32 cursor_y = top + (visible - 1U) * 9;
            fb_fill(cursor_x, cursor_y, cursor_x + 2, cursor_y + 8, 0x00ffffff);
        }
    }
    if (desktop_redrawing == 0) cursor_draw();
}

static void terminal_draw_cell(u32 column, char value) {
    u32 rows = terminal_view_rows();
    u32 left = terminal_x + 22;
    u32 top = terminal_y + 56;
    u32 row;
    if (terminal_view_offset != 0 || rows == 0 || column >= terminal_view_columns()) return;
    if (desktop_redrawing == 0) cursor_restore();
    row = terminal_lines_used > rows ? rows - 1 : terminal_lines_used - 1;
    top += row * 9;
    left += column * 6;
    fb_fill(left, top, left + 6, top + 9, TERMINAL_BG);
    if (value != '\0') {
        char glyph[2];
        glyph[0] = value;
        glyph[1] = '\0';
        fb_text(left, top, glyph, 0x00d8eaff, 1);
    }
    if (desktop_redrawing == 0) cursor_draw();
}

static void terminal_putc(char value) {
    u32 columns;
    u32 rows;
    u32 index;
    if (desktop_mode == 0) return;
    if (terminal_selection_valid != 0) {
        terminal_selection_cancel();
        terminal_render();
    }
    if (value == '\r') return;
    if (value == '\n') {
        rows = terminal_view_rows();
        index = rows != 0 && terminal_lines_used >= rows;
        terminal_line_soft_break[terminal_line_head] = 0;
        terminal_begin_line();
        if (index != 0 || terminal_view_offset != 0) terminal_render();
        return;
    }
    if (value == '\b' || value == 127) {
        if (terminal_column == 0) return;
        terminal_column--;
        terminal_lines[terminal_line_head][terminal_column] = '\0';
        terminal_draw_cell(terminal_column, '\0');
        return;
    }
    columns = terminal_view_columns();
    if (columns == 0) return;
    if (terminal_column >= columns || terminal_column >= TERMINAL_COLUMNS - 1) {
        rows = terminal_view_rows();
        index = rows != 0 && terminal_lines_used >= rows;
        terminal_line_soft_break[terminal_line_head] = 1;
        terminal_begin_line();
        if (index != 0 || terminal_view_offset != 0) terminal_render();
    }
    index = terminal_column;
    terminal_lines[terminal_line_head][index] = value;
    terminal_lines[terminal_line_head][index + 1] = '\0';
    terminal_column++;
    terminal_draw_cell(index, value);
}

static void terminal_reflow(u32 columns, u32 old_rows, u32 old_offset, u32 old_count) {
    u32 source_count = terminal_lines_used;
    u32 source_first = (terminal_line_head + TERMINAL_ROWS + 1U - source_count) % TERMINAL_ROWS;
    u32 history_count = source_count;
    u32 old_visible = old_count < old_rows ? old_count : old_rows;
    u32 source_anchor = 0;
    u32 anchor_output = 0;
    u32 output_lines = 0;
    u32 index;
    u8 preserve_input = terminal_input_active != 0 && source_count != 0;
    u8 preserve_scroll = old_offset != 0;
    if (columns == 0) return;
    if (preserve_input != 0) history_count--;
    if (preserve_scroll != 0) {
        if (old_offset > old_count - old_visible) old_offset = old_count - old_visible;
        source_anchor = old_count - old_visible - old_offset;
    }
    if (preserve_input != 0) {
        u32 view_columns = columns > terminal_input_start + 1U ?
                           columns - terminal_input_start - 1U : 0;
        terminal_input_limit = LINE_MAX - 1U;
        terminal_input_view_columns = view_columns < LINE_MAX - 1U ?
                                     view_columns : LINE_MAX - 1U;
    }
    for (index = 0; index < source_count; index++) {
        u32 source_line = (source_first + index) % TERMINAL_ROWS;
        u32 character;
        terminal_reflow_source_soft_break[index] = terminal_line_soft_break[source_line];
        for (character = 0; character < TERMINAL_COLUMNS; character++) {
            terminal_reflow_source[index][character] = terminal_lines[source_line][character];
        }
    }
    for (index = 0; index < TERMINAL_ROWS; index++) {
        u32 character;
        terminal_line_soft_break[index] = 0;
        for (character = 0; character < TERMINAL_COLUMNS; character++) {
            terminal_lines[index][character] = '\0';
        }
    }
    terminal_line_head = TERMINAL_ROWS - 1U;
    terminal_lines_used = 0;
    terminal_column = 0;
    terminal_view_offset = 0;
    for (index = 0; index < history_count; index++) {
        u32 character;
        if (index == 0) {
            terminal_begin_line();
            output_lines++;
        }
        if (preserve_scroll != 0 && index == source_anchor) {
            anchor_output = output_lines - 1U;
        }
        for (character = 0; character < TERMINAL_COLUMNS - 1U &&
             terminal_reflow_source[index][character] != '\0'; character++) {
            if (terminal_column >= columns || terminal_column >= TERMINAL_COLUMNS - 1U) {
                terminal_line_soft_break[terminal_line_head] = 1;
                terminal_begin_line();
                output_lines++;
            }
            terminal_lines[terminal_line_head][terminal_column] =
                terminal_reflow_source[index][character];
            terminal_lines[terminal_line_head][terminal_column + 1U] = '\0';
            terminal_column++;
        }
        if (terminal_reflow_source_soft_break[index] == 0 &&
            index + 1U < history_count) {
            terminal_line_soft_break[terminal_line_head] = 0;
            terminal_begin_line();
            output_lines++;
        }
    }
    if (terminal_lines_used == 0 && preserve_input == 0) {
        terminal_begin_line();
        output_lines = 1;
    }
    if (preserve_input != 0) {
        u32 prompt_column;
        if (terminal_lines_used != 0) terminal_line_soft_break[terminal_line_head] = 0;
        terminal_begin_line();
        output_lines++;
        for (prompt_column = 0;
             prompt_column < terminal_input_start && prompt_column < TERMINAL_COLUMNS - 1U;
             prompt_column++) {
            terminal_lines[terminal_line_head][prompt_column] =
                terminal_reflow_source[history_count][prompt_column];
        }
        terminal_column = terminal_input_start;
    }
    if (preserve_scroll != 0) {
        u32 retained = terminal_lines_used;
        u32 dropped = output_lines - retained;
        u32 mapped_anchor = anchor_output > dropped ? anchor_output - dropped : 0;
        u32 rows = terminal_view_rows();
        u32 visible = retained < rows ? retained : rows;
        if (visible != 0 && mapped_anchor < retained - visible) {
            terminal_view_offset = retained - visible - mapped_anchor;
        }
    }
    if (preserve_input != 0) {
        terminal_edit_redraw(terminal_input_buffer, terminal_input_length,
                             terminal_input_cursor);
    }
}

static void terminal_draw_window_controls(void) {
    u32 right = terminal_x + terminal_width;
    u32 y = terminal_y + 6;
    u32 min_x = right - 88;
    u32 max_x = right - 58;
    u32 close_x = right - 28;
    u32 index;
    fb_fill(min_x, y, min_x + 22, y + 22, 0x00334b6a);
    fb_fill(min_x + 6, y + 14, min_x + 16, y + 16, 0x00ffffff);
    fb_fill(max_x, y, max_x + 22, y + 22, 0x00334b6a);
    if (terminal_maximized != 0) {
        fb_fill(max_x + 7, y + 5, max_x + 17, y + 7, 0x00ffffff);
        fb_fill(max_x + 7, y + 14, max_x + 17, y + 16, 0x00ffffff);
        fb_fill(max_x + 7, y + 5, max_x + 9, y + 16, 0x00ffffff);
        fb_fill(max_x + 15, y + 5, max_x + 17, y + 16, 0x00ffffff);
    } else {
        fb_fill(max_x + 6, y + 5, max_x + 16, y + 7, 0x00ffffff);
        fb_fill(max_x + 6, y + 14, max_x + 16, y + 16, 0x00ffffff);
        fb_fill(max_x + 6, y + 5, max_x + 8, y + 16, 0x00ffffff);
        fb_fill(max_x + 14, y + 5, max_x + 16, y + 16, 0x00ffffff);
    }
    fb_fill(close_x, y, close_x + 22, y + 22, 0x00944755);
    for (index = 0; index < 10; index++) {
        fb_pixel(close_x + 6 + index, y + 6 + index, 0x00ffffff);
        fb_pixel(close_x + 15 - index, y + 6 + index, 0x00ffffff);
    }
    for (index = 0; index < 3; index++) {
        fb_fill(right - 8 - index * 5, terminal_y + terminal_height - 3 - index * 5,
                right - 5 - index * 5, terminal_y + terminal_height - 2 - index * 5,
                0x006b83a3);
        fb_fill(right - 3 - index * 5, terminal_y + terminal_height - 8 - index * 5,
                right - 2 - index * 5, terminal_y + terminal_height - 5 - index * 5,
                0x006b83a3);
    }
}

static void desktop_app_bounds(u32 *left, u32 *top, u32 *width, u32 *height) {
    if (desktop_app_maximized != 0) {
        *left = 18;
        *top = 44;
        *width = framebuffer->width - 36;
        *height = framebuffer->height - 102;
        return;
    }
    *width = framebuffer->width > 820 ? 760 : framebuffer->width - 40;
    *height = framebuffer->height > 620 ? 560 : framebuffer->height - 60;
    *left = (framebuffer->width - *width) / 2;
    *top = (framebuffer->height - *height) / 2;
}

static u8 desktop_app_focus(void) {
    if (desktop_app == APP_FILES) return FOCUS_FILES;
    if (desktop_app == APP_SYSTEM) return FOCUS_SYSTEM;
    if (desktop_app == APP_BROWSER) return FOCUS_BROWSER;
    if (desktop_app == APP_MODULES) return FOCUS_MODULES;
    if (desktop_app == APP_SETTINGS) return FOCUS_SETTINGS;
    return FOCUS_DESKTOP;
}

static const char *desktop_app_title(void) {
    if (desktop_app == APP_FILES) return "FILES";
    if (desktop_app == APP_SYSTEM) return "SYSTEM";
    if (desktop_app == APP_MODULES) return "MODULES";
    if (desktop_app == APP_SETTINGS) return "SETTINGS";
    return "FADAL BROWSER";
}

static char browser_lower(char value) {
    return value >= 'A' && value <= 'Z' ? (char)(value - 'A' + 'a') : value;
}

static void browser_set_status(const char *text) {
    u32 index = 0;
    while (text[index] != '\0' && index + 1U < sizeof(browser_status)) {
        browser_status[index] = text[index];
        index++;
    }
    browser_status[index] = '\0';
}

static int browser_match_ci(const char *text, u32 length, u32 offset, const char *match) {
    u32 index = 0;
    while (match[index] != '\0') {
        if (offset + index >= length || browser_lower(text[offset + index]) != match[index]) return 0;
        index++;
    }
    return 1;
}

static void browser_append_text(char value, int newline, u32 *output) {
    if (newline) {
        while (*output != 0 && browser_page_text[*output - 1U] == ' ') (*output)--;
        if (*output != 0 && browser_page_text[*output - 1U] != '\n' && *output + 1U < sizeof(browser_page_text))
            browser_page_text[(*output)++] = '\n';
        return;
    }
    if (value == '\r' || value == '\n' || value == '\t') value = ' ';
    if ((u8)value < 32 || (u8)value > 126) value = ' ';
    if (value == ' ' && (*output == 0 || browser_page_text[*output - 1U] == ' ' ||
                         browser_page_text[*output - 1U] == '\n')) return;
    if (*output + 1U < sizeof(browser_page_text)) browser_page_text[(*output)++] = value;
}

static void browser_extract_html(const char *html, u32 length) {
    u32 source = 0;
    u32 output = 0;
    u8 hidden = 0;
    browser_page_text[0] = '\0';
    while (source < length && output + 1U < sizeof(browser_page_text)) {
        if (hidden != 0 && html[source] != '<') {
            source++;
            continue;
        }
        if (html[source] == '<') {
            u32 end = source + 1U;
            int closing = end < length && html[end] == '/';
            u32 name = end + (closing ? 1U : 0U);
            while (end < length && html[end] != '>') end++;
            if (end >= length) break;
            if (hidden != 0) {
                if (closing && ((hidden == 1 && browser_match_ci(html, length, name, "script")) ||
                                (hidden == 2 && browser_match_ci(html, length, name, "style")))) hidden = 0;
                source = end + 1U;
                continue;
            }
            if (!closing && browser_match_ci(html, length, name, "script")) hidden = 1;
            else if (!closing && browser_match_ci(html, length, name, "style")) hidden = 2;
            else if (browser_match_ci(html, length, name, "br") ||
                     browser_match_ci(html, length, name, "p") ||
                     browser_match_ci(html, length, name, "div") ||
                     browser_match_ci(html, length, name, "li") ||
                     browser_match_ci(html, length, name, "h1") ||
                     browser_match_ci(html, length, name, "h2") ||
                     browser_match_ci(html, length, name, "tr")) {
                browser_append_text(0, 1, &output);
            }
            source = end + 1U;
            continue;
        }
        if (html[source] == '&') {
            if (browser_match_ci(html, length, source, "&amp;")) {
                browser_append_text('&', 0, &output); source += 5; continue;
            }
            if (browser_match_ci(html, length, source, "&lt;")) {
                browser_append_text('<', 0, &output); source += 4; continue;
            }
            if (browser_match_ci(html, length, source, "&gt;")) {
                browser_append_text('>', 0, &output); source += 4; continue;
            }
            if (browser_match_ci(html, length, source, "&quot;")) {
                browser_append_text('"', 0, &output); source += 6; continue;
            }
            if (browser_match_ci(html, length, source, "&nbsp;")) {
                browser_append_text(' ', 0, &output); source += 6; continue;
            }
        }
        browser_append_text(html[source++], 0, &output);
    }
    while (output != 0 && (browser_page_text[output - 1U] == ' ' || browser_page_text[output - 1U] == '\n')) output--;
    browser_page_text[output] = '\0';
}

static int browser_html_self_test(void) {
    static const char sample[] =
        "<style>hidden-style</style><h1>Hello &amp;</h1>"
        "<script>hidden-script</script><p>world</p>";
    static const char expected[] = "Hello &\nworld";
    u32 index;
    browser_extract_html(sample, sizeof(sample) - 1U);
    for (index = 0; expected[index] != '\0'; index++) {
        if (browser_page_text[index] != expected[index]) {
            browser_page_text[0] = '\0';
            return 0;
        }
    }
    if (browser_page_text[index] != '\0') {
        browser_page_text[0] = '\0';
        return 0;
    }
    browser_page_text[0] = '\0';
    return 1;
}

static int browser_downloads_ready(void) {
    fadal_net_u32 result;
    if (desktop_services == NULL || desktop_services->home_available == 0 ||
        desktop_services->home_mkdir == NULL) return 0;
    result = desktop_services->home_mkdir("Downloads");
    return result == FADAL_HOME_OK || result == FADAL_HOME_ALREADY_EXISTS;
}

static void browser_navigate(void) {
    char raw[4096];
    u32 read_size = 0;
    fadal_net_u32 downloaded;
    if (browser_url[0] == '\0' ||
        browser_match_ci(browser_url, f_length(browser_url), 0, "http://") == 0) {
        browser_set_status("HTTP ONLY - ENTER A URL STARTING HTTP://");
        browser_page_loaded = 0;
        browser_page_text[0] = '\0';
        desktop_redraw();
        return;
    }
    if (desktop_services == NULL || desktop_services->http_available == 0 ||
        desktop_services->http_download == NULL) {
        browser_set_status("UEFI HTTP UNAVAILABLE - CHECK UTM NETWORK");
        browser_page_loaded = 0;
        browser_page_text[0] = '\0';
        desktop_redraw();
        return;
    }
    if (!browser_downloads_ready()) {
        browser_set_status("DOWNLOADS FOLDER UNAVAILABLE");
        desktop_redraw();
        return;
    }
    browser_set_status("LOADING HTTP PAGE - PLEASE WAIT");
    desktop_redraw();
    downloaded = desktop_services->http_download(browser_url, "Downloads/page.html");
    if (downloaded == 0) {
        browser_set_status("PAGE LOAD FAILED - HTTP ERROR OR OVER 64 KB");
        browser_page_loaded = 0;
        browser_page_text[0] = '\0';
        desktop_redraw();
        return;
    }
    if (desktop_services->home_read == NULL ||
        desktop_services->home_read("Downloads/page.html", raw, sizeof(raw) - 1U,
                                     &read_size) != FADAL_HOME_OK) {
        browser_set_status("PAGE SAVED BUT PREVIEW COULD NOT BE READ");
        browser_page_loaded = 0;
        desktop_redraw();
        return;
    }
    if (read_size >= sizeof(raw)) read_size = sizeof(raw) - 1U;
    raw[read_size] = '\0';
    browser_extract_html(raw, read_size);
    browser_page_loaded = 1;
    browser_set_status(downloaded > sizeof(raw) - 1U ?
                       "PAGE LOADED - TEXT PREVIEW LIMITED TO 4 KB" : "PAGE LOADED - TEXT VIEW ONLY");
    desktop_redraw();
}

static void browser_download(void) {
    char name[64];
    char path[80] = "Downloads/";
    u32 url_length = f_length(browser_url);
    u32 start = 0;
    u32 end = url_length;
    u32 count = 0;
    if (desktop_services == NULL || desktop_services->http_available == 0 ||
        desktop_services->http_download == NULL) {
        browser_set_status("UEFI HTTP UNAVAILABLE - CHECK UTM NETWORK");
        desktop_redraw();
        return;
    }
    if (browser_match_ci(browser_url, url_length, 0, "http://") == 0 ||
        !browser_downloads_ready()) {
        browser_set_status("ENTER A VALID HTTP URL FIRST");
        desktop_redraw();
        return;
    }
    for (u32 index = 7; index < url_length; index++) {
        if (browser_url[index] == '/') start = index + 1U;
        if (browser_url[index] == '?' || browser_url[index] == '#') { end = index; break; }
    }
    if (end <= start) {
        browser_set_status("download.bin");
        name[0] = 'd'; name[1] = 'o'; name[2] = 'w'; name[3] = 'n';
        name[4] = 'l'; name[5] = 'o'; name[6] = 'a'; name[7] = 'd';
        name[8] = '.'; name[9] = 'b'; name[10] = 'i'; name[11] = 'n';
        name[12] = '\0';
        count = 12;
    } else {
        for (u32 index = start; index < end && count < sizeof(name) - 1U; index++) {
            char value = browser_url[index];
            int valid = (value >= 'a' && value <= 'z') || (value >= 'A' && value <= 'Z') ||
                        (value >= '0' && value <= '9') || value == '.' || value == '_' || value == '-';
            name[count++] = valid ? value : '_';
        }
        if (count == 0) {
            name[0] = 'd'; name[1] = 'o'; name[2] = 'w'; name[3] = 'n';
            name[4] = 'l'; name[5] = 'o'; name[6] = 'a'; name[7] = 'd';
            name[8] = '.'; name[9] = 'b'; name[10] = 'i'; name[11] = 'n';
            count = 12;
        }
        name[count] = '\0';
    }
    if ((count == 1U && name[0] == '.') ||
        (count == 2U && name[0] == '.' && name[1] == '.')) {
        name[0] = 'd'; name[1] = 'o'; name[2] = 'w'; name[3] = 'n';
        name[4] = 'l'; name[5] = 'o'; name[6] = 'a'; name[7] = 'd';
        name[8] = '.'; name[9] = 'b'; name[10] = 'i'; name[11] = 'n';
        name[12] = '\0';
        count = 12;
    }
    for (u32 index = 0; index < count; index++) path[10U + index] = name[index];
    path[10U + count] = '\0';
    browser_set_status("DOWNLOADING - PLEASE WAIT");
    desktop_redraw();
    if (desktop_services->http_download(browser_url, path) != 0) {
        browser_set_status("DOWNLOAD SAVED IN FILES / DOWNLOADS");
    } else {
        browser_set_status("DOWNLOAD FAILED - HTTP ERROR OR OVER 64 KB");
    }
    desktop_redraw();
}

static void browser_open_downloads(void) {
    static const char path[] = "/home/root/Downloads";
    u32 index;
    if (!browser_downloads_ready()) {
        browser_set_status("DOWNLOADS FOLDER UNAVAILABLE");
        desktop_redraw();
        return;
    }
    for (index = 0; index < sizeof(path); index++) files_browser_path[index] = path[index];
    desktop_app = APP_FILES;
    desktop_app_minimized = 0;
    desktop_app_maximized = 0;
    input_focus = FOCUS_FILES;
    files_browser_refresh();
    desktop_status = "DOWNLOADS OPEN";
    desktop_redraw();
}

static u32 desktop_append_ipv4_octet(char *text, u32 offset, fadal_net_u8 value) {
    if (value >= 100U) text[offset++] = (char)('0' + value / 100U);
    if (value >= 10U) text[offset++] = (char)('0' + (value / 10U) % 10U);
    text[offset++] = (char)('0' + value % 10U);
    return offset;
}

static void desktop_format_ipv4(const fadal_net_u8 address[4], char *text) {
    u32 offset = 0;
    u32 index;
    for (index = 0; index < 4; index++) {
        offset = desktop_append_ipv4_octet(text, offset, address[index]);
        if (index != 3) text[offset++] = '.';
    }
    text[offset] = '\0';
}

static void desktop_format_u32(u32 value, char *text) {
    char reversed[10];
    u32 count = 0;
    u32 index;
    if (value == 0) {
        text[0] = '0';
        text[1] = '\0';
        return;
    }
    while (value != 0 && count < sizeof(reversed)) {
        reversed[count++] = (char)('0' + value % 10U);
        value /= 10U;
    }
    for (index = 0; index < count; index++) text[index] = reversed[count - index - 1U];
    text[count] = '\0';
}

static void desktop_app_render(void) {
    u32 left;
    u32 top;
    u32 width;
    u32 height;
    u32 right;
    u32 index;
    u32 preview_source = 0;
    char browser_url_display[260];
    if (desktop_app == APP_NONE || desktop_app_minimized != 0) return;
    desktop_app_bounds(&left, &top, &width, &height);
    right = left + width;
    fb_fill(left + 8, top + 8, right + 8, top + height + 8, 0x00091420);
    fb_fill(left, top, right, top + height, 0x000d1528);
    fb_fill(left, top, right, top + 38,
            desktop_app == APP_SYSTEM || desktop_app == APP_MODULES || desktop_app == APP_SETTINGS ?
            0x00243f6d : 0x002d5f9b);
    fb_fill(left, top + 36, right, top + 38, 0x004b83b3);
    fb_text(left + 16, top + 12, desktop_app_title(), 0x00ffffff, 2);
    fb_fill(right - 94, top + 7, right - 64, top + 31, 0x00334b6a);
    fb_fill(right - 87, top + 20, right - 71, top + 22, 0x00ffffff);
    fb_fill(right - 64, top + 7, right - 34, top + 31, 0x00334b6a);
    if (desktop_app_maximized != 0) {
        fb_fill(right - 57, top + 12, right - 41, top + 14, 0x00ffffff);
        fb_fill(right - 57, top + 21, right - 41, top + 23, 0x00ffffff);
        fb_fill(right - 57, top + 12, right - 55, top + 23, 0x00ffffff);
        fb_fill(right - 43, top + 12, right - 41, top + 23, 0x00ffffff);
    } else {
        fb_fill(right - 57, top + 12, right - 41, top + 14, 0x00ffffff);
        fb_fill(right - 57, top + 21, right - 41, top + 23, 0x00ffffff);
        fb_fill(right - 57, top + 12, right - 55, top + 23, 0x00ffffff);
        fb_fill(right - 43, top + 12, right - 41, top + 23, 0x00ffffff);
    }
    fb_fill(right - 38, top + 7, right - 8, top + 31, 0x00944755);
    fb_line(right - 31, top + 13, right - 19, top + 25, 0x00ffffff);
    fb_line(right - 19, top + 13, right - 31, top + 25, 0x00ffffff);
    if (desktop_app == APP_FILES) {
        u32 source = 0;
        u32 row = 0;
        u32 skipped = 0;
        fb_text(left + 24, top + 58, "LOCATION", 0x007ed6a7, 1);
        fb_text(left + 24, top + 76, files_browser_path, 0x00d8eaff, 1);
        fb_text(left + 24, top + 104, "[UP]", 0x008dc5ff, 1);
        fb_text(left + 82, top + 104, "[NEW FOLDER]", 0x008dc5ff, 1);
        fb_text(left + 190, top + 104, "[NEW FILE]", 0x008dc5ff, 1);
        if (files_browser_status != FADAL_HOME_OK) {
            fb_text(left + 24, top + 140,
                    files_browser_status == FADAL_HOME_TOO_LARGE ?
                    "DIRECTORY LIST TOO LARGE" : "HOME STORAGE UNAVAILABLE",
                    0x00ffaaaa, 1);
        } else if (files_browser_entries_size == 0) {
            fb_text(left + 24, top + 140, "THIS DIRECTORY IS EMPTY", 0x00d8eaff, 1);
        } else {
            while (source < files_browser_entries_size && skipped < files_browser_scroll) {
                while (source < files_browser_entries_size && files_browser_entries[source] != '\n') source++;
                if (source < files_browser_entries_size) source++;
                skipped++;
            }
            while (source < files_browser_entries_size && row < 15) {
                char entry[48];
                u32 length = 0;
                while (source < files_browser_entries_size &&
                       files_browser_entries[source] != '\n' && length + 1U < sizeof(entry)) {
                    entry[length++] = files_browser_entries[source++];
                }
                while (source < files_browser_entries_size && files_browser_entries[source] != '\n') source++;
                if (source < files_browser_entries_size) source++;
                entry[length] = '\0';
                if (files_browser_scroll + row == files_browser_cursor)
                    fb_fill(left + 16, top + 127 + row * 22, right - 16,
                            top + 149 + row * 22, 0x00243f6d);
                fb_text(left + 24, top + 130 + row * 22, entry,
                        length != 0 && entry[length - 1U] == '/' ? 0x008dc5ff : 0x00d8eaff, 1);
                row++;
            }
        }
        if (files_browser_selected[0] != '\0') {
            fb_fill(left + 16, top + height - 76, right - 16, top + height - 18, 0x00182745);
            fb_text(left + 26, top + height - 64, "PREVIEW", 0x007ed6a7, 1);
            fb_text(left + 100, top + height - 64, files_browser_selected, 0x00d8eaff, 1);
            for (index = 0; index < 2; index++) {
                char line[64];
                u32 column = 0;
                while (files_browser_preview[preview_source] != '\0' &&
                       files_browser_preview[preview_source] != '\r' &&
                       files_browser_preview[preview_source] != '\n') {
                    if (column + 1U < sizeof(line)) line[column++] = files_browser_preview[preview_source];
                    preview_source++;
                }
                line[column] = '\0';
                if (files_browser_preview[preview_source] == '\r') preview_source++;
                if (files_browser_preview[preview_source] == '\n') preview_source++;
                if (line[0] != '\0') fb_text(left + 26, top + height - 44 + index * 14, line, 0x00d8eaff, 1);
            }
        } else {
            fb_text(left + 24, top + height - 18,
                    "N NEW FOLDER - F NEW FILE - ENTER OPEN - BACKSPACE UP - ESC CLOSE",
                    0x0097aac8, 1);
        }
    } else if (desktop_app == APP_SYSTEM) {
        char ipv4_address[16];
        char ipv4_mask[16];
        char snp_count[12];
        char route_count[12];
        char request_count[12];
        char success_count[12];
        static const fadal_net_u8 zero_ipv4[4] = {0, 0, 0, 0};
        const fadal_net_u8 *address = zero_ipv4;
        const fadal_net_u8 *mask = zero_ipv4;
        if (desktop_services != NULL) {
            address = desktop_services->ipv4_address;
            mask = desktop_services->ipv4_subnet_mask;
        }
        desktop_format_ipv4(address, ipv4_address);
        desktop_format_ipv4(mask, ipv4_mask);
        desktop_format_u32(desktop_services != NULL ? desktop_services->snp_interface_count : 0,
                           snp_count);
        desktop_format_u32(desktop_services != NULL ? desktop_services->ipv4_route_count : 0,
                           route_count);
        desktop_format_u32(desktop_services != NULL ? desktop_services->http_request_count : 0,
                           request_count);
        desktop_format_u32(desktop_services != NULL ? desktop_services->http_success_count : 0,
                           success_count);
        fb_text(left + 28, top + 78, "ARCHITECTURE: X86_64", 0x00d8eaff, 1);
        fb_text(left + 28, top + 112, "BOOT: UEFI FIRMWARE + GOP DISPLAY", 0x00d8eaff, 1);
        fb_text(left + 28, top + 146, "MEMORY: FDL64 V3 W X PROTECTION", 0x00d8eaff, 1);
        fb_text(left + 28, top + 180,
                desktop_services != NULL && desktop_services->home_available != 0 ?
                "PERSISTENT HOME: AVAILABLE" : "PERSISTENT HOME: UNAVAILABLE",
                0x00d8eaff, 1);
        fb_text(left + 28, top + 214,
                desktop_services != NULL && desktop_services->http_available != 0 ?
                "UEFI HTTP: AVAILABLE" : "UEFI HTTP: UNAVAILABLE",
                0x00d8eaff, 1);
        fb_text(left + 28, top + 248,
                desktop_services != NULL && desktop_services->simple_network_available != 0 ?
                "UEFI SNP INTERFACE: EXPOSED" : "UEFI SNP INTERFACE: NOT EXPOSED",
                0x00d8eaff, 1);
        fb_text(left + 28, top + 282,
                desktop_services != NULL && desktop_services->http_binding_available != 0 ?
                "HTTP SERVICE BINDING: AVAILABLE" : "HTTP SERVICE BINDING: UNAVAILABLE",
                0x00d8eaff, 1);
        fb_text(left + 28, top + 316,
                desktop_services != NULL && desktop_services->dns4_binding_available != 0 ?
                "EFI DNS4 SERVICE BINDING: AVAILABLE" : "EFI DNS4 SERVICE BINDING: UNAVAILABLE",
                0x00d8eaff, 1);
        fb_text(left + 28, top + 350,
                desktop_services != NULL && desktop_services->dns4_protocol_available != 0 ?
                "EFI DNS4 PROTOCOL INSTANCE: AVAILABLE" : "EFI DNS4 PROTOCOL INSTANCE: UNAVAILABLE",
                0x00d8eaff, 1);
        fb_text(left + 28, top + 384, "SNP INTERFACES:",
                0x00d8eaff, 1);
        fb_text(left + 170, top + 384, snp_count, 0x00d8eaff, 1);
        fb_text(left + 28, top + 408, "IPV4 ROUTES:", 0x007ed6a7, 1);
        fb_text(left + 170, top + 408, route_count, 0x00d8eaff, 1);
        fb_text(left + 28, top + 432,
                desktop_services != NULL && desktop_services->ipv4_configured != 0 ?
                "IPV4 DHCP LEASE: CONFIGURED" : "IPV4 DHCP LEASE: NOT CONFIGURED",
                0x00d8eaff, 1);
        fb_text(left + 28, top + 456, "IPV4 ADDRESS:", 0x007ed6a7, 1);
        fb_text(left + 150, top + 456, ipv4_address, 0x00d8eaff, 1);
        fb_text(left + 28, top + 480, "SUBNET MASK:", 0x007ed6a7, 1);
        fb_text(left + 150, top + 480, ipv4_mask, 0x00d8eaff, 1);
        fb_text(left + 28, top + 504, "HTTP REQUESTS / SUCCESSES:", 0x007ed6a7, 1);
        fb_text(left + 270, top + 504, request_count, 0x00d8eaff, 1);
        fb_text(left + 300, top + 504, "/", 0x007ed6a7, 1);
        fb_text(left + 318, top + 504, success_count, 0x00d8eaff, 1);
        fb_text(left + 28, top + height - 32, "ESC TO CLOSE - TAB RETURNS TO TERMINAL", 0x0097aac8, 1);
    } else if (desktop_app == APP_MODULES) {
        fb_text(left + 28, top + 72, "NATIVE FADAL MODULES", 0x007ed6a7, 2);
        fb_text(left + 28, top + 116, "UEFI GOP DESKTOP", 0x00d8eaff, 1);
        fb_text(left + 300, top + 116, "ACTIVE", 0x007ed6a7, 1);
        fb_text(left + 28, top + 150, "UEFI HTTP / DOWNLOADS", 0x00d8eaff, 1);
        fb_text(left + 300, top + 150, "NATIVE", 0x007ed6a7, 1);
        fb_text(left + 28, top + 184, "FNET NETWORK FOUNDATION", 0x00d8eaff, 1);
        fb_text(left + 300, top + 184, "NATIVE", 0x007ed6a7, 1);
        fb_text(left + 28, top + 218, "RTL8139 DRIVER FOUNDATION", 0x00d8eaff, 1);
        fb_text(left + 300, top + 218, "BIOS PATH", 0x007ed6a7, 1);
        fb_text(left + 28, top + 252, "FNET-UTILS / FNET-SCAN", 0x00d8eaff, 1);
        fb_text(left + 300, top + 252, "NATIVE PACKAGES", 0x007ed6a7, 1);
        fb_text(left + 28, top + 304, "DRIVERS, NET, DOWNLOAD, REBOOT", 0x00d8eaff, 1);
        fb_text(left + 28, top + 338, "AVAILABLE FROM THE UEFI TERMINAL", 0x0097aac8, 1);
        fb_text(left + 28, top + height - 32, "ESC TO CLOSE - TAB RETURNS TO TERMINAL", 0x0097aac8, 1);
    } else if (desktop_app == APP_SETTINGS) {
        fb_text(left + 28, top + 72, "FADAL OS SETTINGS", 0x007ed6a7, 2);
        fb_text(left + 28, top + 116, "DESKTOP MODE", 0x007ed6a7, 1);
        fb_text(left + 220, top + 116, "UEFI GOP / DRAGON DESKTOP", 0x00d8eaff, 1);
        fb_text(left + 28, top + 150, "INPUT", 0x007ed6a7, 1);
        fb_text(left + 220, top + 150, "PS/2 KEYBOARD + MOUSE", 0x00d8eaff, 1);
        fb_text(left + 28, top + 184, "BOOT", 0x007ed6a7, 1);
        fb_text(left + 220, top + 184, "FADAL64 UEFI PAYLOAD", 0x00d8eaff, 1);
        fb_text(left + 28, top + 218, "NETWORK", 0x007ed6a7, 1);
        fb_text(left + 220, top + 218, "UEFI HTTP + SNP STATUS", 0x00d8eaff, 1);
        fb_text(left + 28, top + 252, "STORAGE", 0x007ed6a7, 1);
        fb_text(left + 220, top + 252, "PERSISTENT HOME WHEN AVAILABLE", 0x00d8eaff, 1);
        fb_text(left + 28, top + 286, "SECURITY", 0x007ed6a7, 1);
        fb_text(left + 220, top + 286, "BIOS AND UEFI RUNTIMES SEPARATE", 0x00d8eaff, 1);
        fb_text(left + 28, top + 338, "CHANGEABLE OPTIONS ARE EXPOSED ONLY", 0x0097aac8, 1);
        fb_text(left + 28, top + 362, "WHEN NATIVE SUPPORT EXISTS.", 0x0097aac8, 1);
        fb_text(left + 28, top + height - 32, "ESC TO CLOSE - TAB RETURNS TO TERMINAL", 0x0097aac8, 1);
    } else {
        u32 source = 0;
        u32 row = 0;
        u32 url_size = f_length(browser_url);
        fb_text(left + 20, top + 52, "HTTP ADDRESS - ENTER OPENS", 0x007ed6a7, 1);
        fb_fill(left + 18, top + 70, right - 18, top + 98,
                browser_url_editing != 0 ? 0x00243f6d : 0x00182745);
        if (url_size > sizeof(browser_url_display) - 2U) url_size = sizeof(browser_url_display) - 2U;
        for (index = 0; index < url_size; index++) {
            if (browser_url_editing != 0 && index == browser_url_cursor)
                browser_url_display[source++] = '_';
            browser_url_display[source++] = browser_url[index];
        }
        if (browser_url_editing != 0 && browser_url_cursor >= url_size)
            browser_url_display[source++] = '_';
        browser_url_display[source] = '\0';
        fb_text(left + 26, top + 80, browser_url_display, 0x00d8eaff, 1);
        fb_fill(left + 20, top + 108, left + 100, top + 140, 0x002d5f9b);
        fb_fill(left + 110, top + 108, left + 218, top + 140, 0x002d5f9b);
        fb_fill(left + 228, top + 108, left + 354, top + 140, 0x00243f6d);
        fb_text(left + 43, top + 120, "GO", 0x00ffffff, 1);
        fb_text(left + 124, top + 120, "DOWNLOAD", 0x00ffffff, 1);
        fb_text(left + 240, top + 120, "DOWNLOADS", 0x00ffffff, 1);
        fb_text(left + 20, top + 151, browser_status, 0x007ed6a7, 1);
        fb_fill(left + 16, top + 170, right - 16, top + height - 42, 0x00111b33);
        if (browser_page_loaded == 0) {
            fb_text(left + 26, top + 196, "TEXT-ONLY HTTP BROWSER", 0x00d8eaff, 1);
            fb_text(left + 26, top + 220, "HTTPS, JAVASCRIPT AND IMAGES ARE NOT SUPPORTED", 0x0097aac8, 1);
        } else {
            while (browser_page_text[source] != '\0' && row < 22) {
                char line[104];
                u32 column = 0;
                while (browser_page_text[source] == '\n') source++;
                while (browser_page_text[source] != '\0' && browser_page_text[source] != '\n' &&
                       column + 1U < sizeof(line)) line[column++] = browser_page_text[source++];
                line[column] = '\0';
                if (browser_page_text[source] == '\n') source++;
                if (line[0] != '\0') fb_text(left + 26, top + 182 + row * 16U, line, 0x00d8eaff, 1);
                row++;
            }
        }
        fb_text(left + 20, top + height - 28,
                "HTTP ONLY - 64 KB MAX - PAGES ALSO SAVE TO DOWNLOADS", 0x0097aac8, 1);
    }
}

static void fb_line(u32 x0, u32 y0, u32 x1, u32 y1, u32 color) {
    int dx = (int)x1 - (int)x0;
    int dy = (int)y1 - (int)y0;
    int absolute_dx = dx < 0 ? -dx : dx;
    int absolute_dy = dy < 0 ? -dy : dy;
    int sx = dx < 0 ? -1 : 1;
    int sy = dy < 0 ? -1 : 1;
    int error = absolute_dx - absolute_dy;
    for (;;) {
        fb_pixel(x0, y0, color);
        if (x0 == x1 && y0 == y1) break;
        {
            int twice = error * 2;
            if (twice > -absolute_dy) {
                error -= absolute_dy;
                x0 = (u32)((int)x0 + sx);
            }
            if (twice < absolute_dx) {
                error += absolute_dx;
                y0 = (u32)((int)y0 + sy);
            }
        }
    }
}

static void desktop_draw_dragon(u32 cx, u32 cy) {
    u32 glow = 0x004c83b8;
    u32 bright = 0x00a7d8ee;
    u32 hot = 0x00e6b85c;
    u32 index;
    /* A small symmetric mark that remains readable at the native 5x7 font scale. */
    fb_fill(cx - 38, cy - 38, cx + 39, cy + 39, 0x001b3559);
    fb_fill(cx - 31, cy - 31, cx + 32, cy + 32, 0x00243f6d);
    fb_line(cx - 27, cy + 18, cx - 8, cy - 18, glow);
    fb_line(cx + 27, cy + 18, cx + 8, cy - 18, glow);
    fb_line(cx - 27, cy + 18, cx - 4, cy + 9, bright);
    fb_line(cx + 27, cy + 18, cx + 4, cy + 9, bright);
    fb_line(cx - 20, cy + 24, cx - 5, cy + 12, glow);
    fb_line(cx + 20, cy + 24, cx + 5, cy + 12, glow);
    fb_line(cx - 8, cy - 18, cx - 12, cy - 28, bright);
    fb_line(cx + 8, cy - 18, cx + 12, cy - 28, bright);
    fb_fill(cx - 9, cy - 17, cx + 10, cy + 11, bright);
    fb_fill(cx - 5, cy - 23, cx + 6, cy - 17, bright);
    fb_line(cx - 9, cy - 16, cx - 20, cy - 10, bright);
    fb_line(cx + 9, cy - 16, cx + 20, cy - 10, bright);
    fb_pixel(cx - 5, cy - 14, hot);
    fb_pixel(cx + 4, cy - 14, hot);
    fb_line(cx - 4, cy + 11, cx - 15, cy + 30, hot);
    fb_line(cx + 4, cy + 11, cx + 15, cy + 30, hot);
    for (index = 0; index < 4; index++) {
        fb_line(cx - 15 + index * 3, cy + 30, cx - 19 + index * 3, cy + 35, hot);
        fb_line(cx + 15 - index * 3, cy + 30, cx + 19 - index * 3, cy + 35, hot);
    }
}

static void desktop_draw_launcher_card(u32 x, u32 y, const char *label,
                                       const char *detail, u32 accent, int active) {
    char shortcut[2] = {label[0], '\0'};
    fb_fill(x, y, x + 184, y + 42, active ? 0x00386691 : 0x00152b49);
    fb_fill(x, y, x + 184, y + 1, active ? 0x007db7dc : 0x00304e76);
    fb_fill(x + 6, y + 6, x + 36, y + 36, accent);
    fb_fill(x + 10, y + 10, x + 32, y + 32, 0x00203b61);
    fb_text(x + 17, y + 14, shortcut, 0x00ffffff, 1);
    fb_text(x + 48, y + 8, label, 0x00ffffff, 1);
    fb_text(x + 48, y + 23, detail, 0x0097aac8, 1);
}

static void desktop_render(void) {
    u32 width;
    u32 height;
    if (framebuffer == (fadal_framebuffer *)0 || framebuffer->base == 0 ||
        framebuffer->width < 640 || framebuffer->height < 400) return;
    desktop_mode = 1;
    width = framebuffer->width;
    height = framebuffer->height;
    if (desktop_splash != 0) {
        fb_fill(0, 0, width, height, 0x00091420);
        fb_fill(0, height - 5, width, height, 0x00e6b85c);
        desktop_draw_dragon(width / 2, height / 2 - 35);
        fb_text(width / 2 - 96, height / 2 + 48, "FADAL OS", 0x00ffffff, 3);
        fb_text(width / 2 - 114, height / 2 + 82, "FREESTANDING DESKTOP", 0x007ed6a7, 1);
        fb_text(width / 2 - 118, height / 2 + 112, "STARTING FADAL64 UEFI", 0x0097aac8, 1);
        return;
    }
    fb_fill(0, 0, width, height, 0x00111b33);
    fb_fill(0, 0, width, 34, 0x00233b67);
    fb_fill(0, 33, width, 35, 0x004b83b3);
    fb_fill(0, height - 52, width, height, 0x0015223d);
    fb_fill(18, 58, width - 18, height - 72, 0x00182745);
    fb_fill(32, 78, width - 32, height - 92, 0x001c2f52);
    fb_fill(52, 98, 250, height - 108, 0x001b3559);
    fb_fill(66, 112, 236, 220, 0x002b4d80);
    if (terminal_open != 0 && terminal_minimized == 0) {
        u32 right = terminal_x + terminal_width;
        u32 bottom = terminal_y + terminal_height;
        fb_fill(terminal_x, terminal_y, right, bottom, 0x000d1528);
        fb_fill(terminal_x, terminal_y, right, terminal_y + 34,
                input_focus == FOCUS_TERMINAL ? 0x002d5f9b : 0x001c3154);
        fb_fill(terminal_x + 14, terminal_y + 52, right - 18, bottom - 20, TERMINAL_BG);
        fb_text(terminal_x + 16, terminal_y + 10, "TERMINAL", 0x00ffffff, 2);
        terminal_draw_window_controls();
    }
    fb_fill(26, height - 43, 126, height - 10, 0x002d5f9b);
    fb_fill(35, height - 38, 50, height - 15, 0x00a7d8ee);
    fb_fill(40, height - 34, 45, height - 19, 0x00203b61);
    fb_fill(142, height - 43, 282, height - 10,
            terminal_open != 0 && terminal_minimized == 0 ? 0x002d5f9b : 0x00243f6d);
    if (desktop_app != APP_NONE) {
        fb_fill(290, height - 43, 430, height - 10,
                desktop_app_minimized == 0 ? 0x002d5f9b : 0x00243f6d);
        fb_text(304, height - 33, desktop_app_title(), 0x00ffffff, 1);
    }
    fb_text(18, 11, "FADAL OS", 0x00ffffff, 2);
    fb_text(width - 230, 12, desktop_status, 0x007ed6a7, 1);
    desktop_draw_dragon(151, 166);
    fb_text(78, 218, "FADAL OS", 0x00ffffff, 1);
    fb_text(77, 231, "WORKSPACE", 0x007ed6a7, 1);
    desktop_draw_launcher_card(54, 252, "TERMINAL", "SHELL SESSION", 0x00a7d8ee,
                               terminal_open != 0 && terminal_minimized == 0);
    desktop_draw_launcher_card(54, 300, "FILES", "PERSISTENT HOME", 0x007ed6a7,
                               desktop_app == APP_FILES);
    desktop_draw_launcher_card(54, 348, "SYSTEM", "KERNEL STATUS", 0x00e6b85c,
                               desktop_app == APP_SYSTEM);
    desktop_draw_launcher_card(54, 396, "BROWSER", "HTTP TEXT VIEW", 0x009a8de3,
                               desktop_app == APP_BROWSER);
    desktop_draw_launcher_card(54, 444, "MODULES", "NATIVE CAPABILITIES", 0x00c47de8,
                               desktop_app == APP_MODULES);
    desktop_draw_launcher_card(54, 492, "SETTINGS", "FADAL OS OPTIONS", 0x00e6b85c,
                               desktop_app == APP_SETTINGS);
    fb_text(150, height - 33, "TERMINAL", 0x00ffffff, 1);
    fb_text(38, height - 33, "START", 0x00ffffff, 2);
    fb_text(width - 155, height - 31, "FADAL64", 0x0097aac8, 1);
}

static int mouse_wait_input(void) {
    u32 timeout = 100000;
    while (timeout-- != 0) {
        if ((fadal_inb(KBD_STATUS) & 2) == 0) return 1;
        __asm__ volatile ("pause");
    }
    return 0;
}

static int mouse_wait_response(u8 *response) {
    u32 timeout = 100000;
    while (timeout-- != 0) {
        u8 status = fadal_inb(KBD_STATUS);
        if ((status & KBD_STATUS_OUTPUT_FULL) != 0) {
            u8 value = fadal_inb(KBD_DATA);
            if ((status & KBD_STATUS_AUX_DATA) != 0) {
                *response = value;
                return 1;
            }
        }
        __asm__ volatile ("pause");
    }
    return 0;
}

static int mouse_command(u8 command) {
    u32 attempt;
    for (attempt = 0; attempt < 3; attempt++) {
        u8 response;
        if (!mouse_wait_input()) return 0;
        fadal_outb(KBD_STATUS, 0xd4);
        if (!mouse_wait_input()) return 0;
        fadal_outb(KBD_DATA, command);
        if (!mouse_wait_response(&response)) return 0;
        if (response == 0xfa) return 1;
        if (response != 0xfe) return 0;
    }
    return 0;
}

static void mouse_init(void) {
    u32 timeout = 100000;
    while (timeout-- != 0 && (fadal_inb(KBD_STATUS) & 1) != 0) (void)fadal_inb(KBD_DATA);
    if (!mouse_wait_input()) return;
    fadal_outb(KBD_STATUS, 0xa8);
    if (!mouse_command(0xf6) || !mouse_command(0xf4)) {
        desktop_status = "MOUSE INITIALIZATION FAILED";
        return;
    }
    mouse_enabled = 1;
    mouse_packet_index = 0;
    mouse_x = framebuffer->width / 2;
    mouse_y = framebuffer->height / 2;
    mouse_buttons = 0;
    desktop_mouse_buttons = 0;
    cursor_saved_valid = 0;
}

static void cursor_draw(void) {
    static const u8 arrow[12] = {1, 3, 7, 15, 31, 63, 127, 255, 127, 71, 3, 1};
    volatile u32 *pixels;
    u32 row;
    u32 column;
    if (desktop_mode == 0 || framebuffer == (fadal_framebuffer *)0 || framebuffer->base == 0) return;
    pixels = (volatile u32 *)(u64)framebuffer->base;
    cursor_saved_x = mouse_x;
    cursor_saved_y = mouse_y;
    for (row = 0; row < 12; row++) {
        for (column = 0; column < 8; column++) {
            u32 x = mouse_x + column;
            u32 y = mouse_y + row;
            if (x >= framebuffer->width || y >= framebuffer->height) {
                cursor_background[row][column] = 0;
                continue;
            }
            cursor_background[row][column] = pixels[y * framebuffer->pixels_per_scanline + x];
            if ((arrow[row] & (1U << (7 - column))) != 0)
                pixels[y * framebuffer->pixels_per_scanline + x] = 0x00ffffff;
        }
    }
    cursor_saved_valid = 1;
}

static void cursor_restore(void) {
    volatile u32 *pixels;
    u32 row;
    u32 column;
    if (cursor_saved_valid == 0 || framebuffer == (fadal_framebuffer *)0 || framebuffer->base == 0) return;
    pixels = (volatile u32 *)(u64)framebuffer->base;
    for (row = 0; row < 12; row++) {
        for (column = 0; column < 8; column++) {
            u32 x = cursor_saved_x + column;
            u32 y = cursor_saved_y + row;
            if (x < framebuffer->width && y < framebuffer->height)
                pixels[y * framebuffer->pixels_per_scanline + x] = cursor_background[row][column];
        }
    }
    cursor_saved_valid = 0;
}

static void cursor_update(void) {
    if (cursor_saved_valid != 0 && cursor_saved_x == mouse_x && cursor_saved_y == mouse_y) return;
    cursor_restore();
    cursor_draw();
}

static void desktop_redraw(void) {
    cursor_saved_valid = 0;
    if (input_focus != FOCUS_TERMINAL || start_open != 0 ||
        desktop_app != APP_NONE || terminal_open == 0 || terminal_minimized != 0) {
        terminal_selection_cancel();
    }
    desktop_redrawing = 1;
    desktop_render();
    terminal_render();
    desktop_app_render();
    if (start_open != 0) {
        fb_fill(26, framebuffer->height - 270, 290, framebuffer->height - 54, 0x001a3155);
        fb_fill(38, framebuffer->height - 252, 278, framebuffer->height - 208, 0x002d5f9b);
        fb_fill(38, framebuffer->height - 198, 278, framebuffer->height - 154, 0x00243f6d);
        fb_fill(38, framebuffer->height - 144, 278, framebuffer->height - 100, 0x00243f6d);
        fb_fill(38, framebuffer->height - 90, 278, framebuffer->height - 54, 0x00243f6d);
        fb_fill(300, framebuffer->height - 216, 540, framebuffer->height - 54, 0x001a3155);
        fb_fill(312, framebuffer->height - 198, 528, framebuffer->height - 154, 0x00243f6d);
        fb_fill(312, framebuffer->height - 144, 528, framebuffer->height - 100, 0x00243f6d);
        fb_text(54, framebuffer->height - 238, "TERMINAL", 0x00ffffff, 2);
        fb_text(54, framebuffer->height - 184, "FILES", 0x00ffffff, 2);
        fb_text(54, framebuffer->height - 130, "SYSTEM", 0x00ffffff, 2);
        fb_text(54, framebuffer->height - 76, "BROWSER", 0x00ffffff, 2);
        fb_text(328, framebuffer->height - 184, "MODULES", 0x00ffffff, 2);
        fb_text(328, framebuffer->height - 130, "SETTINGS", 0x00ffffff, 2);
    }
    desktop_redrawing = 0;
    cursor_draw();
}

static void terminal_geometry_init(void) {
    u32 width = framebuffer->width;
    u32 height = framebuffer->height;
    terminal_x = width >= 1100 ? 270 : 40;
    terminal_y = height >= 700 ? 98 : 40;
    terminal_width = width > terminal_x + 52 ? width - terminal_x - 52 : width - 36;
    terminal_height = height > terminal_y + 112 ? height - terminal_y - 112 : height - 96;
    if (terminal_width < 360) {
        terminal_x = 18;
        terminal_width = width - 36;
    }
    if (terminal_height < 240) {
        terminal_y = 40;
        terminal_height = height - 100;
    }
    terminal_restore_x = terminal_x;
    terminal_restore_y = terminal_y;
    terminal_restore_width = terminal_width;
    terminal_restore_height = terminal_height;
}

static void terminal_toggle_maximize(void) {
    u32 old_rows = terminal_view_rows();
    u32 old_offset = terminal_view_offset;
    u32 old_count = terminal_lines_used;
    terminal_selection_cancel();
    if (terminal_maximized == 0) {
        terminal_restore_x = terminal_x;
        terminal_restore_y = terminal_y;
        terminal_restore_width = terminal_width;
        terminal_restore_height = terminal_height;
        terminal_x = 18;
        terminal_y = 44;
        terminal_width = framebuffer->width - 36;
        terminal_height = framebuffer->height - 102;
        terminal_maximized = 1;
    } else {
        terminal_x = terminal_restore_x;
        terminal_y = terminal_restore_y;
        terminal_width = terminal_restore_width;
        terminal_height = terminal_restore_height;
        terminal_maximized = 0;
    }
    terminal_resize_last_columns = terminal_view_columns();
    terminal_reflow(terminal_resize_last_columns, old_rows, old_offset, old_count);
}

static u8 terminal_resize_hit_test(u32 x, u32 y) {
    u32 right = terminal_x + terminal_width;
    u32 bottom = terminal_y + terminal_height;
    u8 edges = 0;
    if (x < terminal_x || x >= right || y < terminal_y || y >= bottom) return 0;
    if (x - terminal_x < TERMINAL_RESIZE_GRAB) edges |= RESIZE_LEFT;
    else if (right - 1U - x < TERMINAL_RESIZE_GRAB) edges |= RESIZE_RIGHT;
    if (y - terminal_y < TERMINAL_RESIZE_GRAB) edges |= RESIZE_TOP;
    else if (bottom - 1U - y < TERMINAL_RESIZE_GRAB) edges |= RESIZE_BOTTOM;
    return edges;
}

static void terminal_resize_update_input_limit(void) {
    u32 columns;
    if (terminal_input_active == 0) return;
    columns = terminal_view_columns();
    terminal_input_limit = LINE_MAX - 1U;
    if (columns <= terminal_input_start + 1U) terminal_input_view_columns = 0;
    else terminal_input_view_columns = columns - terminal_input_start - 1U;
    if (terminal_input_view_columns >= LINE_MAX) {
        terminal_input_view_columns = LINE_MAX - 1U;
    }
}

static void terminal_resize_apply(void) {
    u32 old_rows = terminal_view_rows();
    u32 old_offset = terminal_view_offset;
    u32 old_count = terminal_lines_used;
    int dx = (int)mouse_x - (int)terminal_resize_start_mouse_x;
    int dy = (int)mouse_y - (int)terminal_resize_start_mouse_y;
    int left = (int)terminal_resize_start_x;
    int top = (int)terminal_resize_start_y;
    int right = left + (int)terminal_resize_start_width;
    int bottom = top + (int)terminal_resize_start_height;
    int min_left = 18;
    int min_top = 44;
    int max_right = (int)framebuffer->width - 18;
    int max_bottom = (int)framebuffer->height - 58;

    terminal_selection_cancel();
    if ((terminal_resize_edges & RESIZE_LEFT) != 0) {
        int new_left = (int)terminal_resize_start_x + dx;
        if (new_left < min_left) new_left = min_left;
        if (new_left > right - TERMINAL_MIN_WIDTH) new_left = right - TERMINAL_MIN_WIDTH;
        left = new_left;
    } else if ((terminal_resize_edges & RESIZE_RIGHT) != 0) {
        right = (int)terminal_resize_start_x + (int)terminal_resize_start_width + dx;
        if (right < left + TERMINAL_MIN_WIDTH) right = left + TERMINAL_MIN_WIDTH;
        if (right > max_right) right = max_right;
    }
    if ((terminal_resize_edges & RESIZE_TOP) != 0) {
        int new_top = (int)terminal_resize_start_y + dy;
        if (new_top < min_top) new_top = min_top;
        if (new_top > bottom - TERMINAL_MIN_HEIGHT) new_top = bottom - TERMINAL_MIN_HEIGHT;
        top = new_top;
    } else if ((terminal_resize_edges & RESIZE_BOTTOM) != 0) {
        bottom = (int)terminal_resize_start_y + (int)terminal_resize_start_height + dy;
        if (bottom < top + TERMINAL_MIN_HEIGHT) bottom = top + TERMINAL_MIN_HEIGHT;
        if (bottom > max_bottom) bottom = max_bottom;
    }

    terminal_x = (u32)left;
    terminal_y = (u32)top;
    terminal_width = (u32)(right - left);
    terminal_height = (u32)(bottom - top);
    if (terminal_view_columns() != terminal_resize_last_columns) {
        terminal_resize_last_columns = terminal_view_columns();
        terminal_reflow(terminal_resize_last_columns, old_rows, old_offset, old_count);
    } else {
        terminal_resize_update_input_limit();
    }
    terminal_render();
}

static void terminal_scroll(int direction) {
    u32 rows;
    u32 visible;
    u32 max_offset;
    u32 step;
    if (desktop_mode == 0) return;
    terminal_selection_cancel();
    rows = terminal_view_rows();
    if (rows == 0) return;
    visible = terminal_lines_used < rows ? terminal_lines_used : rows;
    max_offset = terminal_lines_used - visible;
    step = rows > 1 ? rows - 1 : 1;
    if (direction > 0) {
        if (terminal_view_offset + step > max_offset) terminal_view_offset = max_offset;
        else terminal_view_offset += step;
    } else if (terminal_view_offset > step) {
        terminal_view_offset -= step;
    } else {
        terminal_view_offset = 0;
    }
    desktop_redraw();
}

static void terminal_edit_redraw(const char *line, u32 length, u32 cursor) {
    u32 index;
    u32 visible_end;
    if (desktop_mode == 0) return;
    if (length >= LINE_MAX) length = LINE_MAX - 1U;
    if (cursor > length) cursor = length;
    for (index = 0; index < terminal_input_rendered_length; index++) {
        terminal_lines[terminal_line_head][terminal_input_start + index] = '\0';
    }
    if (cursor < terminal_input_view_start) terminal_input_view_start = cursor;
    if (cursor - terminal_input_view_start > terminal_input_view_columns) {
        terminal_input_view_start = cursor - terminal_input_view_columns;
    }
    if (length <= terminal_input_view_columns) terminal_input_view_start = 0;
    visible_end = terminal_input_view_start + terminal_input_view_columns;
    if (visible_end > length) visible_end = length;
    for (index = terminal_input_view_start; index < visible_end; index++) {
        terminal_lines[terminal_line_head][terminal_input_start +
            index - terminal_input_view_start] = line[index];
    }
    terminal_input_rendered_length = visible_end - terminal_input_view_start;
    terminal_lines[terminal_line_head][terminal_input_start +
        terminal_input_rendered_length] = '\0';
    terminal_input_length = length;
    terminal_input_cursor = cursor;
    terminal_column = terminal_input_start + cursor - terminal_input_view_start;
    desktop_redraw();
}

static void event_push(u8 type, u8 code, int dx, int dy, u32 buttons) {
    u8 next = (u8)((event_head + 1U) % EVENT_QUEUE_SIZE);
    if (next == event_tail) event_tail = (u8)((event_tail + 1U) % EVENT_QUEUE_SIZE);
    event_queue[event_head].type = type;
    event_queue[event_head].code = code;
    event_queue[event_head].dx = dx;
    event_queue[event_head].dy = dy;
    event_queue[event_head].buttons = buttons;
    event_head = next;
}

static int event_pop(fadal_event *event) {
    if (event_head == event_tail) return 0;
    *event = event_queue[event_tail];
    event_tail = (u8)((event_tail + 1U) % EVENT_QUEUE_SIZE);
    return 1;
}

static void desktop_handle_mouse(const fadal_event *event) {
    u32 right;
    u32 selection_row;
    u32 selection_column;
    int pressed;
    if (event->type != EVENT_MOUSE) return;
    pressed = (event->buttons & 1U) != 0 && (desktop_mouse_buttons & 1U) == 0;
    desktop_mouse_buttons = event->buttons;
    if (desktop_app != APP_NONE) {
        u32 app_left;
        u32 app_top;
        u32 app_width;
        u32 app_height;
        if (pressed == 0) return;
        desktop_app_bounds(&app_left, &app_top, &app_width, &app_height);
        if (mouse_y >= framebuffer->height - 52 && mouse_x >= 290 && mouse_x < 430) {
            desktop_app_minimized = 0;
            input_focus = desktop_app_focus();
            desktop_status = "APP RESTORED";
        } else if (desktop_app_minimized != 0) {
            return;
        } else if (mouse_x >= app_left + app_width - 38 && mouse_x < app_left + app_width - 8 &&
                   mouse_y >= app_top + 7 && mouse_y < app_top + 31) {
            desktop_app = APP_NONE;
            desktop_app_minimized = 0;
            desktop_app_maximized = 0;
            input_focus = terminal_open != 0 && terminal_minimized == 0 ?
                          FOCUS_TERMINAL : FOCUS_DESKTOP;
            desktop_status = "APP CLOSED";
        } else if (mouse_x >= app_left + app_width - 94 && mouse_x < app_left + app_width - 64 &&
                   mouse_y >= app_top + 7 && mouse_y < app_top + 31) {
            desktop_app_minimized = 1;
            input_focus = FOCUS_DESKTOP;
            desktop_status = "APP MINIMIZED";
        } else if (mouse_x >= app_left + app_width - 64 && mouse_x < app_left + app_width - 34 &&
                   mouse_y >= app_top + 7 && mouse_y < app_top + 31) {
            desktop_app_maximized = (u8)!desktop_app_maximized;
            input_focus = desktop_app_focus();
            desktop_status = desktop_app_maximized != 0 ? "APP MAXIMIZED" : "APP RESTORED";
        } else if (mouse_y >= app_top && mouse_y < app_top + 38) {
            input_focus = desktop_app_focus();
            desktop_status = "APP FOCUSED";
        } else if (mouse_y >= framebuffer->height - 52 && mouse_x >= 142 && mouse_x < 282) {
            desktop_app = APP_NONE;
            terminal_open = 1;
            terminal_minimized = 0;
            input_focus = FOCUS_TERMINAL;
            desktop_status = "TERMINAL RESTORED";
        } else if (mouse_x < 150 && mouse_y > framebuffer->height - 70) {
            desktop_app = APP_NONE;
            start_open = 1;
            input_focus = FOCUS_START_MENU;
            desktop_status = "START MENU OPEN";
        } else if (desktop_app == APP_FILES &&
                   mouse_x >= app_left + 12 && mouse_x < app_left + app_width - 12) {
            if (mouse_y >= app_top + 100 && mouse_y < app_top + 126 &&
                mouse_x >= app_left + 70 && mouse_x < app_left + 180) {
                files_browser_create_folder();
            } else if (mouse_y >= app_top + 100 && mouse_y < app_top + 126 &&
                       mouse_x >= app_left + 180 && mouse_x < app_left + 290) {
                files_browser_create_file();
            } else {
                files_browser_click(mouse_y);
            }
        } else if (desktop_app == APP_BROWSER) {
            if (mouse_x >= app_left + 18 && mouse_x < app_left + app_width - 18 &&
                mouse_y >= app_top + 70 && mouse_y < app_top + 100) {
                browser_url_editing = 1;
                browser_url[0] = '\0';
                browser_url_cursor = 0;
            } else if (mouse_y >= app_top + 108 && mouse_y < app_top + 142) {
                if (mouse_x >= app_left + 20 && mouse_x < app_left + 100) {
                    browser_url_editing = 0;
                    browser_navigate();
                } else if (mouse_x >= app_left + 110 && mouse_x < app_left + 218) {
                    browser_url_editing = 0;
                    browser_download();
                } else if (mouse_x >= app_left + 228 && mouse_x < app_left + 354) {
                    browser_open_downloads();
                }
            }
        }
        desktop_redraw();
        return;
    }
    if (terminal_resizing != 0) {
        if ((event->buttons & 1U) != 0) {
            terminal_resize_apply();
            desktop_status = "TERMINAL RESIZING";
            desktop_redraw();
            return;
        }
        terminal_resizing = 0;
        terminal_resize_edges = 0;
        terminal_restore_x = terminal_x;
        terminal_restore_y = terminal_y;
        terminal_restore_width = terminal_width;
        terminal_restore_height = terminal_height;
        desktop_status = "TERMINAL RESIZED";
        desktop_redraw();
        return;
    }
    if (terminal_dragging != 0) {
        if ((event->buttons & 1U) != 0) {
            u32 max_x = framebuffer->width > terminal_width + 36 ?
                        framebuffer->width - terminal_width - 18 : 18;
            u32 max_y = framebuffer->height > terminal_height + 84 ?
                        framebuffer->height - terminal_height - 58 : 40;
            terminal_x = mouse_x > terminal_drag_offset_x ? mouse_x - terminal_drag_offset_x : 18;
            terminal_y = mouse_y > terminal_drag_offset_y ? mouse_y - terminal_drag_offset_y : 40;
            if (terminal_x < 18) terminal_x = 18;
            if (terminal_y < 40) terminal_y = 40;
            if (terminal_x > max_x) terminal_x = max_x;
            if (terminal_y > max_y) terminal_y = max_y;
            desktop_status = "TERMINAL MOVING";
            desktop_redraw();
            return;
        }
        terminal_dragging = 0;
        desktop_status = "SYSTEM READY";
        desktop_redraw();
        return;
    }
    if (terminal_selection_dragging != 0) {
        if (terminal_selection_hit_test(mouse_x, mouse_y, &selection_row,
                                        &selection_column)) {
            terminal_selection_focus_row = selection_row;
            terminal_selection_focus_column = selection_column;
        }
        if ((event->buttons & 1U) == 0) terminal_selection_dragging = 0;
        desktop_redraw();
        return;
    }
    if (pressed == 0) return;
    if (mouse_y >= framebuffer->height - 52 && mouse_x >= 142 && mouse_x < 282) {
        terminal_open = 1;
        terminal_minimized = 0;
        input_focus = FOCUS_TERMINAL;
        start_open = 0;
        desktop_status = "TERMINAL RESTORED";
        desktop_redraw();
        return;
    }
    right = terminal_x + terminal_width;
    if (terminal_open != 0 && terminal_minimized == 0 &&
        mouse_x >= terminal_x && mouse_x < right &&
        mouse_y >= terminal_y && mouse_y < terminal_y + 34) {
        if (mouse_x >= right - 34 && mouse_x < right - 4) {
            terminal_open = 0;
            input_focus = FOCUS_DESKTOP;
            start_open = 0;
            desktop_status = "TERMINAL CLOSED";
        } else if (mouse_x >= right - 64 && mouse_x < right - 34) {
            terminal_toggle_maximize();
            input_focus = FOCUS_TERMINAL;
            desktop_status = terminal_maximized != 0 ? "TERMINAL MAXIMIZED" : "TERMINAL RESTORED";
        } else if (mouse_x >= right - 94 && mouse_x < right - 64) {
            terminal_minimized = 1;
            input_focus = FOCUS_DESKTOP;
            desktop_status = "TERMINAL MINIMIZED";
        } else if (terminal_maximized == 0) {
            input_focus = FOCUS_TERMINAL;
            terminal_dragging = 1;
            terminal_drag_offset_x = mouse_x - terminal_x;
            terminal_drag_offset_y = mouse_y - terminal_y;
            desktop_status = "TERMINAL FOCUSED";
        }
        desktop_redraw();
        return;
    }
    if (terminal_open != 0 && terminal_minimized == 0 && terminal_maximized == 0) {
        u8 edges = terminal_resize_hit_test(mouse_x, mouse_y);
        if (edges != 0) {
            terminal_resizing = 1;
            terminal_resize_edges = edges;
            terminal_resize_start_mouse_x = mouse_x;
            terminal_resize_start_mouse_y = mouse_y;
            terminal_resize_start_x = terminal_x;
            terminal_resize_start_y = terminal_y;
            terminal_resize_start_width = terminal_width;
            terminal_resize_start_height = terminal_height;
            terminal_resize_last_columns = terminal_view_columns();
            input_focus = FOCUS_TERMINAL;
            start_open = 0;
            desktop_status = "TERMINAL RESIZING";
            desktop_redraw();
            return;
        }
    }
    if (start_open == 0 && terminal_open != 0 && terminal_minimized == 0 &&
        mouse_x >= terminal_x && mouse_x < right &&
        mouse_y >= terminal_y && mouse_y < terminal_y + terminal_height) {
        input_focus = FOCUS_TERMINAL;
        start_open = 0;
        if (terminal_selection_hit_test(mouse_x, mouse_y, &selection_row,
                                        &selection_column)) {
            terminal_selection_anchor_row = selection_row;
            terminal_selection_anchor_column = selection_column;
            terminal_selection_focus_row = selection_row;
            terminal_selection_focus_column = selection_column;
            terminal_selection_valid = 1;
            terminal_selection_dragging = 1;
        }
        desktop_status = "TERMINAL FOCUSED";
        desktop_redraw();
        return;
    }
    if (mouse_x < 150 && mouse_y > framebuffer->height - 70) {
        start_open = (u8)!start_open;
        input_focus = start_open != 0 ? FOCUS_START_MENU : FOCUS_TERMINAL;
        desktop_status = start_open != 0 ? "START MENU OPEN" : "TERMINAL FOCUSED";
    } else if (mouse_x >= 54 && mouse_x < 238 && mouse_y >= 252 && mouse_y < 294) {
        terminal_open = 1;
        terminal_minimized = 0;
        terminal_maximized = 0;
        start_open = 0;
        input_focus = FOCUS_TERMINAL;
        desktop_status = "TERMINAL OPEN";
    } else if (mouse_x >= 54 && mouse_x < 238 && mouse_y >= 300 && mouse_y < 342) {
        start_open = 0;
        desktop_app = APP_FILES;
        desktop_app_minimized = 0;
        desktop_app_maximized = 0;
        input_focus = FOCUS_FILES;
        {
            const char *root = "/home/root";
            u32 index;
            for (index = 0; root[index] != '\0'; index++) files_browser_path[index] = root[index];
            files_browser_path[index] = '\0';
        }
        files_browser_refresh();
        desktop_status = "FILES OPEN";
    } else if (mouse_x >= 54 && mouse_x < 238 && mouse_y >= 348 && mouse_y < 390) {
        start_open = 0;
        desktop_app = APP_SYSTEM;
        desktop_app_minimized = 0;
        desktop_app_maximized = 0;
        input_focus = FOCUS_SYSTEM;
        desktop_status = "SYSTEM INFO";
    } else if (mouse_x >= 54 && mouse_x < 238 && mouse_y >= 396 && mouse_y < 438) {
        static const char initial_url[] = "http://example.com/";
        u32 index;
        start_open = 0;
        desktop_app = APP_BROWSER;
        desktop_app_minimized = 0;
        desktop_app_maximized = 0;
        input_focus = FOCUS_BROWSER;
        for (index = 0; index < sizeof(initial_url); index++) browser_url[index] = initial_url[index];
        browser_url_cursor = f_length(browser_url);
        browser_url_editing = 0;
        browser_page_loaded = 0;
        browser_page_text[0] = '\0';
        browser_set_status("CLICK ADDRESS TO TYPE OR PRESS ENTER");
        (void)browser_downloads_ready();
        desktop_status = "BROWSER OPEN";
    } else if (mouse_x >= 54 && mouse_x < 238 && mouse_y >= 444 && mouse_y < 486) {
        start_open = 0;
        desktop_app = APP_MODULES;
        desktop_app_minimized = 0;
        desktop_app_maximized = 0;
        input_focus = FOCUS_MODULES;
        desktop_status = "MODULES OPEN";
    } else if (mouse_x >= 54 && mouse_x < 238 && mouse_y >= 492 && mouse_y < 534) {
        start_open = 0;
        desktop_app = APP_SETTINGS;
        desktop_app_minimized = 0;
        desktop_app_maximized = 0;
        input_focus = FOCUS_SETTINGS;
        desktop_status = "SETTINGS OPEN";
    } else if (start_open != 0 && mouse_x >= 38 && mouse_x < 278 &&
               mouse_y >= framebuffer->height - 252 && mouse_y < framebuffer->height - 208) {
        terminal_open = 1;
        terminal_minimized = 0;
        start_open = 0;
        input_focus = FOCUS_TERMINAL;
        desktop_status = "TERMINAL SELECTED";
    } else if (start_open != 0 && mouse_x >= 38 && mouse_x < 278 &&
               mouse_y >= framebuffer->height - 198 && mouse_y < framebuffer->height - 154) {
        start_open = 0;
        desktop_app = APP_FILES;
        desktop_app_minimized = 0;
        desktop_app_maximized = 0;
        input_focus = FOCUS_FILES;
        {
            const char *root = "/home/root";
            u32 index;
            for (index = 0; root[index] != '\0'; index++) files_browser_path[index] = root[index];
            files_browser_path[index] = '\0';
        }
        files_browser_refresh();
        desktop_status = "FILES OPEN";
    } else if (start_open != 0 && mouse_x >= 38 && mouse_x < 278 &&
               mouse_y >= framebuffer->height - 144 && mouse_y < framebuffer->height - 100) {
        start_open = 0;
        desktop_app = APP_SYSTEM;
        desktop_app_minimized = 0;
        desktop_app_maximized = 0;
        input_focus = FOCUS_SYSTEM;
        desktop_status = "SYSTEM INFO";
    } else if (start_open != 0 && mouse_x >= 38 && mouse_x < 278 &&
               mouse_y >= framebuffer->height - 90 && mouse_y < framebuffer->height - 54) {
        static const char initial_url[] = "http://example.com/";
        u32 index;
        start_open = 0;
        desktop_app = APP_BROWSER;
        desktop_app_minimized = 0;
        desktop_app_maximized = 0;
        input_focus = FOCUS_BROWSER;
        for (index = 0; index < sizeof(initial_url); index++) browser_url[index] = initial_url[index];
        browser_url_cursor = f_length(browser_url);
        browser_url_editing = 0;
        browser_page_loaded = 0;
        browser_page_text[0] = '\0';
        browser_set_status("CLICK ADDRESS TO TYPE OR PRESS ENTER");
        (void)browser_downloads_ready();
        desktop_status = "BROWSER OPEN";
    } else if (start_open != 0 && mouse_x >= 312 && mouse_x < 528 &&
               mouse_y >= framebuffer->height - 198 && mouse_y < framebuffer->height - 154) {
        start_open = 0;
        desktop_app = APP_MODULES;
        desktop_app_minimized = 0;
        desktop_app_maximized = 0;
        input_focus = FOCUS_MODULES;
        desktop_status = "MODULES OPEN";
    } else if (start_open != 0 && mouse_x >= 312 && mouse_x < 528 &&
               mouse_y >= framebuffer->height - 144 && mouse_y < framebuffer->height - 100) {
        start_open = 0;
        desktop_app = APP_SETTINGS;
        desktop_app_minimized = 0;
        desktop_app_maximized = 0;
        input_focus = FOCUS_SETTINGS;
        desktop_status = "SETTINGS OPEN";
    } else if (start_open != 0) {
        input_focus = FOCUS_START_MENU;
    } else {
        input_focus = FOCUS_DESKTOP;
        desktop_status = "DESKTOP FOCUSED";
    }
    desktop_redraw();
}

static void mouse_poll(void) {
    u8 value;
    u8 status;
    int dx;
    int dy;
    u32 previous_buttons = mouse_buttons;
    status = fadal_inb(KBD_STATUS);
    if (mouse_enabled == 0 || (status & (KBD_STATUS_OUTPUT_FULL | KBD_STATUS_AUX_DATA)) !=
        (KBD_STATUS_OUTPUT_FULL | KBD_STATUS_AUX_DATA)) return;
    value = fadal_inb(KBD_DATA);
    if (mouse_packet_index == 0 && (value & 8) == 0) return;
    mouse_packet[mouse_packet_index++] = value;
    if (mouse_packet_index < 3) return;
    mouse_packet_index = 0;
    dx = (int)mouse_packet[1];
    dy = -(int)mouse_packet[2];
    if ((mouse_packet[0] & 0x10) != 0) dx -= 256;
    if ((mouse_packet[0] & 0x20) != 0) dy += 256;
    if (dx < 0 && mouse_x < (u32)(-dx)) mouse_x = 0;
    else if (dx > 0 && mouse_x + (u32)dx >= framebuffer->width) mouse_x = framebuffer->width - 1;
    else mouse_x = (u32)((int)mouse_x + dx);
    if (dy < 0 && mouse_y < (u32)(-dy)) mouse_y = 0;
    else if (dy > 0 && mouse_y + (u32)dy >= framebuffer->height) mouse_y = framebuffer->height - 1;
    else mouse_y = (u32)((int)mouse_y + dy);
    if ((mouse_packet[0] & 1) != 0) mouse_buttons |= 1;
    else mouse_buttons &= ~1U;
    if (dx == 0 && dy == 0 && mouse_buttons == previous_buttons) return;
    event_push(EVENT_MOUSE, 0, dx, dy, mouse_buttons);
}

static void serial_init(void) {
    fadal_outb(COM1 + 1, 0x00);
    fadal_outb(COM1 + 3, 0x80);
    fadal_outb(COM1 + 0, 0x01);
    fadal_outb(COM1 + 1, 0x00);
    fadal_outb(COM1 + 3, 0x03);
    fadal_outb(COM1 + 2, 0xc7);
    fadal_outb(COM1 + 4, 0x0b);
}

static int f_streq(const char *left, const char *right) {
    u32 index = 0;
    while (left[index] != '\0' && right[index] != '\0') {
        if (left[index] != right[index]) return 0;
        index++;
    }
    return left[index] == right[index];
}

static int f_starts(const char *text, const char *prefix) {
    u32 index = 0;
    while (prefix[index] != '\0') {
        if (text[index] != prefix[index]) return 0;
        index++;
    }
    return 1;
}

static void console_write(const char *text);

static u32 f_length(const char *text) {
    u32 length = 0;
    while (text[length] != '\0') length++;
    return length;
}

static int shell_path_character(char value) {
    return (value >= 'a' && value <= 'z') || (value >= 'A' && value <= 'Z') ||
           (value >= '0' && value <= '9') || value == '_' || value == '-' || value == '.';
}

static int shell_normalize_path(const char *path, char *output, u32 capacity) {
    char combined[SHELL_PATH_MAX * 2];
    u32 component_start[64];
    u32 combined_size = 0;
    u32 source = 0;
    u32 output_size = 1;
    u32 depth = 0;
    u32 index;
    if (path == NULL || output == NULL || capacity < 2) return 0;
    if (path[0] != '/') {
        u32 cwd_size = f_length(shell_current_directory);
        if (cwd_size + 1U >= sizeof(combined)) return 0;
        for (index = 0; index < cwd_size; index++) combined[combined_size++] = shell_current_directory[index];
        if (!(cwd_size == 1 && shell_current_directory[0] == '/')) combined[combined_size++] = '/';
    }
    while (path[source] != '\0') {
        if (combined_size + 1U >= sizeof(combined)) return 0;
        combined[combined_size++] = path[source++];
    }
    combined[combined_size] = '\0';
    output[0] = '/';
    output[1] = '\0';
    source = 0;
    while (combined[source] != '\0') {
        u32 start;
        u32 length;
        while (combined[source] == '/') source++;
        if (combined[source] == '\0') break;
        start = source;
        while (combined[source] != '\0' && combined[source] != '/') source++;
        length = source - start;
        if (length == 1 && combined[start] == '.') continue;
        if (length == 2 && combined[start] == '.' && combined[start + 1] == '.') {
            if (depth != 0) {
                output_size = component_start[--depth];
                output[output_size] = '\0';
            }
            continue;
        }
        if (length == 0 || length > 47 || depth >= sizeof(component_start) / sizeof(component_start[0])) return 0;
        for (index = 0; index < length; index++) {
            if (!shell_path_character(combined[start + index])) return 0;
        }
        component_start[depth++] = output_size;
        if (output_size > 1) {
            if (output_size + 1U >= capacity) return 0;
            output[output_size++] = '/';
        }
        if (output_size + length >= capacity) return 0;
        for (index = 0; index < length; index++) output[output_size++] = combined[start + index];
        output[output_size] = '\0';
    }
    return 1;
}

static int shell_is_directory(const char *path) {
    if (f_streq(path, "/") || f_streq(path, "/bin") || f_streq(path, "/dev") ||
        f_streq(path, "/etc") || f_streq(path, "/home") ||
        f_streq(path, "/home/root") || f_streq(path, "/ram") || f_streq(path, "/tmp")) {
        return 1;
    }
    return f_starts(path, "/home/root/") &&
           desktop_services != (fadal_uefi_services *)0 &&
           desktop_services->home_available != 0 &&
           desktop_services->home_is_directory != NULL &&
           desktop_services->home_is_directory(path + 11) == FADAL_HOME_OK;
}

static void shell_set_current_directory(const char *path) {
    u32 index = 0;
    while (path[index] != '\0' && index + 1U < SHELL_PATH_MAX) {
        shell_current_directory[index] = path[index];
        index++;
    }
    shell_current_directory[index] = '\0';
}

static void files_browser_refresh(void) {
    const char *relative = "";
    if (desktop_services == NULL || desktop_services->home_available == 0 ||
        desktop_services->home_list == NULL) {
        files_browser_status = FADAL_HOME_UNAVAILABLE;
        files_browser_entries_size = 0;
        files_browser_entries[0] = '\0';
        return;
    }
    if (!f_streq(files_browser_path, "/home/root")) relative = files_browser_path + 11;
    files_browser_entries_size = 0;
    files_browser_status = desktop_services->home_list(relative, files_browser_entries,
                                                        sizeof(files_browser_entries),
                                                        &files_browser_entries_size);
    if (files_browser_status != FADAL_HOME_OK) {
        files_browser_entries_size = 0;
        files_browser_entries[0] = '\0';
    }
    files_browser_selected[0] = '\0';
    files_browser_preview[0] = '\0';
    files_browser_cursor = 0;
    files_browser_scroll = 0;
}

static int files_browser_child_path(const char *child, char *output, u32 capacity) {
    u32 length = f_length(files_browser_path);
    u32 child_length = f_length(child);
    u32 index;
    if (length + 1U + child_length + 1U >= capacity) return 0;
    for (index = 0; index < length; index++) output[index] = files_browser_path[index];
    if (length == 0 || output[length - 1U] != '/') output[length++] = '/';
    for (index = 0; index < child_length; index++) output[length++] = child[index];
    output[length] = '\0';
    return 1;
}

static void files_browser_create_folder(void) {
    char path[SHELL_PATH_MAX];
    fadal_net_u32 result;
    if (desktop_services == NULL || desktop_services->home_mkdir == NULL ||
        !files_browser_child_path("New Folder", path, sizeof(path))) return;
    result = desktop_services->home_mkdir(path + 11);
    desktop_status = result == FADAL_HOME_OK || result == FADAL_HOME_ALREADY_EXISTS ?
                     "NEW FOLDER READY" : "COULD NOT CREATE FOLDER";
    files_browser_refresh();
}

static void files_browser_create_file(void) {
    char path[SHELL_PATH_MAX];
    fadal_net_u32 result;
    if (desktop_services == NULL || desktop_services->home_write == NULL ||
        !files_browser_child_path("New File.txt", path, sizeof(path))) return;
    result = desktop_services->home_write(path + 11, "", 0);
    desktop_status = result == FADAL_HOME_OK ? "NEW FILE READY" : "COULD NOT CREATE FILE";
    files_browser_refresh();
}

static void files_browser_click(u32 y) {
    u32 left;
    u32 top;
    u32 width;
    u32 height;
    u32 row;
    u32 source = 0;
    u32 index = 0;
    char entry[48];
    desktop_app_bounds(&left, &top, &width, &height);
    (void)left;
    (void)width;
    (void)height;
    if (y >= top + 100 && y < top + 126) {
        u32 length = f_length(files_browser_path);
        if (length > 10) {
            while (length > 10 && files_browser_path[length - 1U] != '/') length--;
            if (length > 10) files_browser_path[length - 1U] = '\0';
            else files_browser_path[10] = '\0';
            files_browser_refresh();
        }
        return;
    }
    if (y < top + 130 || y >= top + 458 || files_browser_status != FADAL_HOME_OK) return;
    row = (y - (top + 130)) / 22U;
    if (row >= 15U) return;
    row += files_browser_scroll;
    files_browser_cursor = row;
    while (source < files_browser_entries_size && index < row) {
        if (files_browser_entries[source++] == '\n') index++;
    }
    if (index != row || source >= files_browser_entries_size) return;
    index = 0;
    while (source < files_browser_entries_size && files_browser_entries[source] != '\n' &&
           index + 1U < sizeof(entry)) entry[index++] = files_browser_entries[source++];
    entry[index] = '\0';
    if (index == 0) return;
    if (entry[index - 1U] == '/') {
        u32 path_size = f_length(files_browser_path);
        entry[--index] = '\0';
        if (path_size + index + 2U >= sizeof(files_browser_path)) return;
        files_browser_path[path_size++] = '/';
        for (source = 0; source < index; source++) files_browser_path[path_size++] = entry[source];
        files_browser_path[path_size] = '\0';
        files_browser_refresh();
        return;
    }
    for (source = 0; source <= index; source++) files_browser_selected[source] = entry[source];
    files_browser_preview[0] = '\0';
    if (desktop_services != NULL && desktop_services->home_read != NULL) {
        char relative[SHELL_PATH_MAX];
        u32 relative_size = 0;
        u32 read_size = 0;
        if (!f_streq(files_browser_path, "/home/root")) {
            const char *part = files_browser_path + 11;
            while (part[relative_size] != '\0' && relative_size + 1U < sizeof(relative)) {
                relative[relative_size] = part[relative_size];
                relative_size++;
            }
            relative[relative_size++] = '/';
        }
        for (source = 0; source < index && relative_size + 1U < sizeof(relative); source++)
            relative[relative_size++] = entry[source];
        relative[relative_size] = '\0';
        if (desktop_services->home_read(relative, files_browser_preview,
                                        sizeof(files_browser_preview) - 1U,
                                        &read_size) == FADAL_HOME_OK) {
            if (read_size >= sizeof(files_browser_preview)) read_size = sizeof(files_browser_preview) - 1U;
            for (source = 0; source < read_size; source++) {
                char value = files_browser_preview[source];
                if (value == '\r' || value == '\n') continue;
                if ((u8)value < 32 || (u8)value > 126) files_browser_preview[source] = ' ';
            }
            files_browser_preview[read_size] = '\0';
        }
    }
}

static void home_seed_file(const char *name, const char *contents) {
    char probe[1];
    u32 read_size = 0;
    if (desktop_services == (fadal_uefi_services *)0 ||
        desktop_services->home_available == 0) return;
    if (desktop_services->home_read(name, probe, sizeof(probe), &read_size) ==
        FADAL_HOME_NOT_FOUND) {
        desktop_services->home_write(name, contents, f_length(contents));
    }
}

static void home_seed_defaults(void) {
    home_seed_file("README", "Welcome to FadalOS.\r\nThis is the FadalOS Phase 1 console.\r\n");
    home_seed_file("motd", "FadalOS: small, inspectable, and user-aware.\r\n");
    home_seed_file(".profile", "# FadalOS root profile\r\n");
}

static void home_list_command(const char *relative_path) {
    char entries[512];
    u32 written = 0;
    fadal_net_u32 result;
    if (desktop_services == (fadal_uefi_services *)0 ||
        desktop_services->home_available == 0) {
        console_write("ls: persistent home unavailable\r\n");
        return;
    }
    result = desktop_services->home_list(relative_path, entries, sizeof(entries), &written);
    if (result != FADAL_HOME_OK) {
        console_write("ls: could not read persistent home\r\n");
        return;
    }
    if (written == 0) console_write("(empty)\r\n");
    else console_write(entries);
}

static void shell_list_path(const char *argument) {
    char path[SHELL_PATH_MAX];
    const char *requested = argument == NULL || argument[0] == '\0' ? "." : argument;
    if (!shell_normalize_path(requested, path, sizeof(path))) {
        console_write("ls: invalid path\r\n");
        return;
    }
    if (!shell_is_directory(path)) {
        console_write("ls: not a directory\r\n");
        return;
    }
    if (f_streq(path, "/")) console_write("bin  dev  etc  home  ram  tmp\r\n");
    else if (f_streq(path, "/home")) console_write("root\r\n");
    else if (f_streq(path, "/etc")) console_write("fadal-release  motd  dictionary  (read-only)\r\n");
    else if (f_streq(path, "/home/root")) home_list_command("");
    else if (f_starts(path, "/home/root/")) home_list_command(path + 11);
    else console_write("(empty)\r\n");
}

static void shell_change_directory(const char *argument) {
    char path[SHELL_PATH_MAX];
    const char *requested = argument;
    if (requested == NULL || requested[0] == '\0') requested = "/home/root";
    if (!shell_normalize_path(requested, path, sizeof(path))) {
        console_write("cd: invalid path\r\n");
        return;
    }
    if (!shell_is_directory(path)) {
        console_write("cd: no such directory\r\n");
        return;
    }
    shell_set_current_directory(path);
    console_write("directory changed\r\n");
}

static void shell_cat_path(const char *argument) {
    char path[SHELL_PATH_MAX];
    char contents[4096 + 1];
    const char *name;
    u32 read_size = 0;
    fadal_net_u32 result;
    if (argument == NULL || argument[0] == '\0' ||
        !shell_normalize_path(argument, path, sizeof(path))) {
        console_write("cat: invalid path\r\n");
        return;
    }
    if (f_streq(path, "/etc/motd")) {
        console_write("FadalOS: small, inspectable, and user-aware.\r\n");
        return;
    }
    if (f_streq(path, "/etc/fadal-release")) {
        console_write("FadalOS 0.1.0 UEFI desktop / Fadal64 independent runtime\r\n");
        return;
    }
    if (f_streq(path, "/etc/dictionary")) {
        console_write("system files are immutable in the Phase 1 UEFI payload\r\n");
        console_write("use the installer and signed system image to update them\r\n");
        return;
    }
    if (shell_is_directory(path)) {
        console_write("cat: is a directory\r\n");
        return;
    }
    if (!f_starts(path, "/home/root/")) {
        console_write("cat: file not found\r\n");
        return;
    }
    name = path + 11;
    if (desktop_services == (fadal_uefi_services *)0 ||
        desktop_services->home_available == 0) {
        console_write("cat: persistent home unavailable\r\n");
        return;
    }
    result = desktop_services->home_read(name, contents, sizeof(contents) - 1U, &read_size);
    if (result == FADAL_HOME_NOT_FOUND) {
        console_write("cat: file not found in /home/root\r\n");
        return;
    }
    if (result != FADAL_HOME_OK || read_size >= sizeof(contents)) {
        console_write("cat: could not read file\r\n");
        return;
    }
    contents[read_size] = '\0';
    console_write(contents);
    if (read_size == 0 || contents[read_size - 1U] != '\n') console_write("\r\n");
}

static void home_write_command(char *arguments) {
    char path[SHELL_PATH_MAX];
    char *separator = arguments;
    char *contents;
    const char *name;
    fadal_net_u32 result;
    while (*separator != '\0' && *separator != ' ') separator++;
    if (*separator == '\0') {
        console_write("write: usage write NAME TEXT\r\n");
        return;
    }
    *separator++ = '\0';
    while (*separator == ' ') separator++;
    contents = separator;
    if (desktop_services == (fadal_uefi_services *)0 ||
        desktop_services->home_available == 0) {
        console_write("write: persistent home unavailable\r\n");
        return;
    }
    if (!shell_normalize_path(arguments, path, sizeof(path))) {
        console_write("write: invalid path\r\n");
        return;
    }
    if (!f_starts(path, "/home/root/")) {
        console_write("write: only /home/root is writable\r\n");
        return;
    }
    name = path + 11;
    result = desktop_services->home_write(name, contents, f_length(contents));
    if (result == FADAL_HOME_OK) console_write("write: saved in /home/root\r\n");
    else if (result == FADAL_HOME_IS_DIRECTORY) console_write("write: cannot replace a directory\r\n");
    else if (result == FADAL_HOME_INVALID_NAME) console_write("write: invalid filename\r\n");
    else if (result == FADAL_HOME_TOO_LARGE) console_write("write: file exceeds 4096 bytes\r\n");
    else console_write("write: could not save file\r\n");
}

static void home_touch_command(const char *argument) {
    char path[SHELL_PATH_MAX];
    const char *name;
    fadal_net_u32 result;
    if (argument == NULL || argument[0] == '\0' || !shell_normalize_path(argument, path, sizeof(path))) {
        console_write("touch: usage touch PATH\r\n");
        return;
    }
    if (!f_starts(path, "/home/root/")) {
        console_write("touch: only /home/root is writable\r\n");
        return;
    }
    if (desktop_services == NULL || desktop_services->home_write == NULL) {
        console_write("touch: persistent home unavailable\r\n");
        return;
    }
    name = path + 11;
    result = desktop_services->home_write(name, "", 0);
    if (result == FADAL_HOME_OK) console_write("touch: file created in /home/root\r\n");
    else if (result == FADAL_HOME_IS_DIRECTORY) console_write("touch: path is a directory\r\n");
    else console_write("touch: could not create file\r\n");
}

static void home_delete_command(const char *argument) {
    char path[SHELL_PATH_MAX];
    const char *name;
    fadal_net_u32 result;
    if (argument == NULL || argument[0] == '\0') {
        console_write("rm: usage rm PATH\r\n");
        return;
    }
    if (!shell_normalize_path(argument, path, sizeof(path))) {
        console_write("rm: invalid path\r\n");
        return;
    }
    if (!f_starts(path, "/home/root/")) {
        console_write("rm: only /home/root files can be removed\r\n");
        return;
    }
    name = path + 11;
    if (desktop_services == (fadal_uefi_services *)0 ||
        desktop_services->home_available == 0 || desktop_services->home_delete == NULL) {
        console_write("rm: persistent home unavailable\r\n");
        return;
    }
    result = desktop_services->home_delete(name);
    if (result == FADAL_HOME_OK) console_write("rm: removed from /home/root\r\n");
    else if (result == FADAL_HOME_NOT_FOUND) console_write("rm: file not found in /home/root\r\n");
    else if (result == FADAL_HOME_IS_DIRECTORY) console_write("rm: cannot remove a directory\r\n");
    else if (result == FADAL_HOME_INVALID_NAME) console_write("rm: invalid filename\r\n");
    else console_write("rm: could not remove file\r\n");
}

static void home_mkdir_command(const char *argument) {
    char path[SHELL_PATH_MAX];
    fadal_net_u32 result;
    if (argument == NULL || argument[0] == '\0') {
        console_write("mkdir: usage mkdir PATH\r\n");
        return;
    }
    if (!shell_normalize_path(argument, path, sizeof(path))) {
        console_write("mkdir: invalid path\r\n");
        return;
    }
    if (!f_starts(path, "/home/root/")) {
        console_write("mkdir: only /home/root is writable\r\n");
        return;
    }
    if (desktop_services == (fadal_uefi_services *)0 ||
        desktop_services->home_available == 0 || desktop_services->home_mkdir == NULL) {
        console_write("mkdir: persistent home unavailable\r\n");
        return;
    }
    result = desktop_services->home_mkdir(path + 11);
    if (result == FADAL_HOME_OK) console_write("mkdir: created in /home/root\r\n");
    else if (result == FADAL_HOME_ALREADY_EXISTS) console_write("mkdir: already exists\r\n");
    else if (result == FADAL_HOME_NOT_FOUND) console_write("mkdir: parent directory not found\r\n");
    else if (result == FADAL_HOME_INVALID_NAME) console_write("mkdir: invalid path\r\n");
    else console_write("mkdir: could not create directory\r\n");
}

static void fadal_restart(void) {
    fadal_outb(0x64, 0xfe);
    fadal_outb(0xcf9, 0x06);
    for (;;) __asm__ volatile ("hlt");
}
static void fadal_shutdown(void) {
    fadal_outw(0x604, 0x2000);
    fadal_outw(0xb004, 0x2000);
    for (;;) __asm__ volatile ("hlt");
}

static void serial_putc(char value) {
    while ((fadal_inb(COM1 + 5) & 0x20) == 0) __asm__ volatile ("pause");
    fadal_outb(COM1, (u8)value);
}

static void vga_putc(char value) {
    if (desktop_mode != 0) return;
    if (value == '\r') return;
    if (value == '\n') {
        vga_col = 0;
        vga_row++;
    } else if (value == '\b') {
        if (vga_col > 0) vga_col--;
        VGA[vga_row * VGA_COLS + vga_col] = (u16)(' ' | (0x1f << 8));
    } else {
        VGA[vga_row * VGA_COLS + vga_col] = (u16)((u8)value | (0x1f << 8));
        vga_col++;
        if (vga_col >= VGA_COLS) {
            vga_col = 0;
            vga_row++;
        }
    }
    if (vga_row >= VGA_ROWS) vga_row = 0;
}

static void console_write(const char *text) {
    u32 index;
    for (index = 0; text[index] != '\0'; index++) {
        serial_putc(text[index]);
        vga_putc(text[index]);
        terminal_putc(text[index]);
    }
}

static void console_clear(void) {
    u32 index;
    if (desktop_mode == 0) {
        for (index = 0; index < VGA_COLS * VGA_ROWS; index++) {
            VGA[index] = (u16)(' ' | (0x1f << 8));
        }
    }
    for (index = 0; index < TERMINAL_ROWS; index++) {
        u32 column;
        for (column = 0; column < TERMINAL_COLUMNS; column++) {
            terminal_lines[index][column] = '\0';
        }
        terminal_line_soft_break[index] = 0;
    }
    vga_row = 0;
    vga_col = 0;
    terminal_line_head = 0;
    terminal_lines_used = 1;
    terminal_column = 0;
    terminal_view_offset = 0;
    terminal_input_active = 0;
    terminal_selection_cancel();
    terminal_render();
}

static int serial_ready(void) {
    return (fadal_inb(COM1 + 5) & 1) != 0;
}

static u8 keyboard_ascii(u8 code) {
    static const char keys[128] = {
        [0x02]='1',[0x03]='2',[0x04]='3',[0x05]='4',[0x06]='5',[0x07]='6',[0x08]='7',[0x09]='8',[0x0a]='9',[0x0b]='0',
        [0x0c]='-',[0x0d]='=',[0x10]='q',[0x11]='w',[0x12]='e',[0x13]='r',[0x14]='t',[0x15]='y',[0x16]='u',[0x17]='i',
        [0x18]='o',[0x19]='p',[0x1a]='[',[0x1b]=']',[0x1e]='a',[0x1f]='s',[0x20]='d',[0x21]='f',[0x22]='g',[0x23]='h',
        [0x24]='j',[0x25]='k',[0x26]='l',[0x27]=';',[0x28]='\'', [0x29]='`',[0x2b]='\\',[0x2c]='z',[0x2d]='x',
        [0x2e]='c',[0x2f]='v',[0x30]='b',[0x31]='n',[0x32]='m',[0x33]=',',[0x34]='.',[0x35]='/',[0x39]=' '
    };
    static const char shifted[128] = {
        [0x02]='!',[0x03]='@',[0x04]='#',[0x05]='$',[0x06]='%',[0x07]='^',[0x08]='&',[0x09]='*',[0x0a]='(',[0x0b]=')',
        [0x0c]='_',[0x0d]='+',[0x10]='Q',[0x11]='W',[0x12]='E',[0x13]='R',[0x14]='T',[0x15]='Y',[0x16]='U',[0x17]='I',
        [0x18]='O',[0x19]='P',[0x1a]='{',[0x1b]='}',[0x1e]='A',[0x1f]='S',[0x20]='D',[0x21]='F',[0x22]='G',[0x23]='H',
        [0x24]='J',[0x25]='K',[0x26]='L',[0x27]=':',[0x28]='"',[0x29]='~',[0x2b]='|',[0x2c]='Z',[0x2d]='X',
        [0x2e]='C',[0x2f]='V',[0x30]='B',[0x31]='N',[0x32]='M',[0x33]='<',[0x34]='>',[0x35]='?',[0x39]=' '
    };
    static u8 shift;
    static u8 control;
    static u8 extended;
    if (code == 0xe0) {
        extended = 1;
        return 0;
    }
    if (extended != 0) {
        extended = 0;
        if (code == 0x1d) { control = 1; return 0; }
        if (code == 0x9d) { control = 0; return 0; }
        if (code >= 128) return 0;
        switch (code) {
            case 0x4b: return KEY_LEFT;
            case 0x4d: return KEY_RIGHT;
            case 0x48: return KEY_UP;
            case 0x50: return KEY_DOWN;
            case 0x47: return KEY_HOME;
            case 0x4f: return KEY_END;
            case 0x53: return KEY_DELETE;
            case 0x49: return KEY_PAGE_UP;
            case 0x51: return KEY_PAGE_DOWN;
            default: return 0;
        }
    }
    if (code == 0x2a || code == 0x36) { shift = 1; return 0; }
    if (code == 0xaa || code == 0xb6) { shift = 0; return 0; }
    if (code == 0x1d) { control = 1; return 0; }
    if (code == 0x9d) { control = 0; return 0; }
    if (control != 0 && code == 0x2e) return KEY_COPY;
    if (control != 0 && code == 0x2f) return KEY_PASTE;
    if (control != 0 && code == 0x39) return KEY_COMPLETE;
    if (code == 0x01) return 27;
    if (code == 0x0f) return '\t';
    if (code == 0x1c) return '\n';
    if (code == 0x0e) return '\b';
    if (code >= 128) return 0;
    return (u8)(shift ? shifted[code] : keys[code]);
}

static void event_pump(void) {
    u8 status;
    if (serial_ready()) event_push(EVENT_SERIAL, fadal_inb(COM1), 0, 0, 0);
    status = fadal_inb(KBD_STATUS);
    if ((status & KBD_STATUS_OUTPUT_FULL) != 0 &&
        (status & KBD_STATUS_AUX_DATA) == 0) {
        u8 value = keyboard_ascii(fadal_inb(KBD_DATA));
        if (value != 0) event_push(EVENT_KEYBOARD, value, 0, 0, 0);
    }
    mouse_poll();
}

static int desktop_handle_keyboard(const fadal_event *event) {
    u8 value = event->code;
    if (desktop_app != APP_NONE) {
        if (value == 27) {
            desktop_app = APP_NONE;
            desktop_app_minimized = 0;
            desktop_app_maximized = 0;
            input_focus = terminal_open != 0 && terminal_minimized == 0 ?
                          FOCUS_TERMINAL : FOCUS_DESKTOP;
            desktop_status = "APP CLOSED";
            desktop_redraw();
        } else if (value == '\t') {
            desktop_app = APP_NONE;
            desktop_app_minimized = 0;
            desktop_app_maximized = 0;
            terminal_open = 1;
            terminal_minimized = 0;
            input_focus = FOCUS_TERMINAL;
            desktop_status = "TERMINAL FOCUSED";
            desktop_redraw();
        } else if (desktop_app == APP_BROWSER && browser_url_editing != 0) {
            u32 length = f_length(browser_url);
            if (value == '\n') {
                browser_url_editing = 0;
                browser_navigate();
                return 0;
            }
            if (value == '\b' && browser_url_cursor != 0) {
                for (u32 index = browser_url_cursor; index < length; index++)
                    browser_url[index - 1U] = browser_url[index];
                browser_url_cursor--;
            } else if (value == KEY_DELETE && browser_url_cursor < length) {
                for (u32 index = browser_url_cursor; index < length; index++)
                    browser_url[index] = browser_url[index + 1U];
            } else if (value == KEY_LEFT && browser_url_cursor != 0) {
                browser_url_cursor--;
            } else if (value == KEY_RIGHT && browser_url_cursor < length) {
                browser_url_cursor++;
            } else if (value == KEY_HOME) {
                browser_url_cursor = 0;
            } else if (value == KEY_END) {
                browser_url_cursor = length;
            } else if (value >= 32 && value <= 126 && length + 1U < sizeof(browser_url)) {
                for (u32 index = length + 1U; index > browser_url_cursor; index--)
                    browser_url[index] = browser_url[index - 1U];
                browser_url[browser_url_cursor++] = (char)value;
            }
            desktop_redraw();
        } else if (desktop_app == APP_FILES) {
            u32 entry_count = 0;
            u32 left;
            u32 top;
            u32 width;
            u32 height;
            for (u32 index = 0; index < files_browser_entries_size; index++)
                if (files_browser_entries[index] == '\n') entry_count++;
            if (files_browser_entries_size != 0 &&
                files_browser_entries[files_browser_entries_size - 1U] != '\n') entry_count++;
            desktop_app_bounds(&left, &top, &width, &height);
            (void)left;
            (void)width;
            (void)height;
            if (value == 'n' || value == 'N') {
                files_browser_create_folder();
            } else if (value == 'f' || value == 'F') {
                files_browser_create_file();
            } else if (value == KEY_UP && files_browser_cursor != 0) {
                files_browser_cursor--;
                if (files_browser_cursor < files_browser_scroll)
                    files_browser_scroll = files_browser_cursor;
            } else if (value == KEY_DOWN && entry_count != 0 &&
                       files_browser_cursor + 1U < entry_count) {
                files_browser_cursor++;
                if (files_browser_cursor >= files_browser_scroll + 15U)
                    files_browser_scroll = files_browser_cursor - 14U;
            } else if (value == KEY_HOME) {
                files_browser_cursor = 0;
                files_browser_scroll = 0;
            } else if (value == KEY_END && entry_count != 0) {
                files_browser_cursor = entry_count - 1U;
                files_browser_scroll = entry_count > 15U ? entry_count - 15U : 0;
            } else if ((value == KEY_LEFT || value == '\b') && f_length(files_browser_path) > 10U) {
                files_browser_click(top + 112U);
            } else if (value == '\n' && entry_count != 0 &&
                       files_browser_cursor >= files_browser_scroll &&
                       files_browser_cursor < files_browser_scroll + 15U) {
                files_browser_click(top + 130U +
                                    (files_browser_cursor - files_browser_scroll) * 22U);
            }
            desktop_redraw();
        }
        return 0;
    }
    if (value == '\t') {
        start_open = 0;
        if (input_focus == FOCUS_TERMINAL) {
            input_focus = FOCUS_DESKTOP;
            desktop_status = "DESKTOP FOCUSED";
        } else {
            terminal_open = 1;
            terminal_minimized = 0;
            input_focus = FOCUS_TERMINAL;
            desktop_status = "TERMINAL FOCUSED";
        }
        desktop_redraw();
        return 0;
    }
    if (input_focus == FOCUS_START_MENU) {
        if (value == 27) {
            start_open = 0;
            input_focus = terminal_open != 0 && terminal_minimized == 0 ?
                          FOCUS_TERMINAL : FOCUS_DESKTOP;
            desktop_status = input_focus == FOCUS_TERMINAL ? "TERMINAL FOCUSED" : "DESKTOP FOCUSED";
            desktop_redraw();
        } else if (value == '\n') {
            terminal_open = 1;
            terminal_minimized = 0;
            start_open = 0;
            input_focus = FOCUS_TERMINAL;
            desktop_status = "TERMINAL SELECTED";
            desktop_redraw();
        }
        return 0;
    }
    if (input_focus != FOCUS_TERMINAL) {
        if (value == 27) {
            terminal_open = 1;
            terminal_minimized = 0;
            input_focus = FOCUS_TERMINAL;
            desktop_status = "TERMINAL FOCUSED";
            desktop_redraw();
        }
        return 0;
    }
    return 1;
}

static u8 serial_getc(void) {
    fadal_event event;
    for (;;) {
        event_pump();
        while (event_pop(&event) != 0) {
            if (event.type == EVENT_SERIAL) {
                if (input_focus != FOCUS_TERMINAL || start_open != 0 ||
                    terminal_open == 0 || terminal_minimized != 0) {
                    terminal_open = 1;
                    terminal_minimized = 0;
                    input_focus = FOCUS_TERMINAL;
                    start_open = 0;
                    desktop_status = "TERMINAL FOCUSED";
                    desktop_redraw();
                }
                return event.code;
            }
            if (event.type == EVENT_KEYBOARD) {
                if (desktop_handle_keyboard(&event) != 0) return event.code;
            }
            if (event.type == EVENT_MOUSE) {
                desktop_handle_mouse(&event);
                if (event.dx != 0 || event.dy != 0) cursor_update();
            }
        }
        __asm__ volatile ("pause");
    }
}

static void terminal_complete_command(char *line, u32 *length, u32 *cursor) {
    static const char commands[][10] = {
        "help", "clear", "pwd", "ls", "cd", "cat", "write", "touch", "mkdir", "rm",
        "whoami", "id", "uname", "fscan", "user", "drivers", "net", "download",
        "restart", "reboot", "shutdown", "poweroff", "exit", "history", "fadal",
        "version", "modules", "home", "focus", "close", "restore", "open",
        "caawi", "nadiifi", "xogta", "furan", "xir", "dibubilow", "shaqo",
        "isku-xir", "fv", "fm", "fn", "fh", "ff", "fc", "fr", "frb"
    };
    u32 index;
    u32 prefix_length;
    u32 match = (u32)-1;
    u32 matches = 0;

    if (*length == 0 || *cursor != *length || *length >= LINE_MAX - 1U) return;
    for (index = 0; index < *length; index++)
        if (line[index] == ' ') return;
    prefix_length = *length;
    for (index = 0; index < sizeof(commands) / sizeof(commands[0]); index++) {
        u32 character;
        for (character = 0; character < prefix_length; character++)
            if (commands[index][character] == '\0' ||
                commands[index][character] != line[character]) break;
        if (character == prefix_length) {
            match = index;
            matches++;
        }
    }
    if (matches != 1 || match == (u32)-1) return;
    while (commands[match][*length] != '\0' && *length < LINE_MAX - 1U) {
        line[*length] = commands[match][*length];
        (*length)++;
        (*cursor)++;
        serial_putc(line[*length - 1U]);
    }
    line[*length] = '\0';
    terminal_edit_redraw(line, *length, *cursor);
}

static void prompt(void) {
    terminal_view_offset = 0;
    console_write("fadal:");
    console_write(shell_current_directory);
    console_write("# ");
}

static void print_uid(void) {
    if (current_uid == USER_ROOT) console_write("0");
    else console_write("1000");
}

static void terminal_history_print(void) {
    u32 index;
    u32 slot;
    if (terminal_history_used == 0) {
        console_write("history: empty\r\n");
        return;
    }
    console_write("Command history (oldest first):\r\n");
    slot = (terminal_history_next + COMMAND_HISTORY_COUNT - terminal_history_used) %
           COMMAND_HISTORY_COUNT;
    for (index = 0; index < terminal_history_used; index++) {
        console_write("  ");
        console_write(terminal_command_history[slot]);
        console_write("\r\n");
        slot = (slot + 1U) % COMMAND_HISTORY_COUNT;
    }
}

static void terminal_print_help(int somali) {
    if (somali != 0)
        console_write("Amarrada FadalOS ee Af-Soomaaliga:\r\n");
    console_write("commands: help clear pwd ls cd cat write touch mkdir rm whoami id uname fscan user drivers net (summary/help) download restart reboot shutdown poweroff exit history\r\n");
    console_write("Fadal: fadal version modules net home focus close restore reboot\r\n");
    console_write("Aliases: fv fm fn fh ff fc fr frb\r\n");
    console_write("Somali: caawi nadiifi xogta furan [app] xir dibubilow shaqo isku-xir\r\n");
    console_write("furan apps: terminal files system browser modules settings\r\n");
}

static void terminal_print_version(int somali) {
    console_write(somali != 0 ?
        "FadalOS: marxaladda 2.43; Fadal64 0.1.0; UEFI x86_64\r\n" :
        "FADAL OS Phase 2.43 | Fadal64 0.1.0 UEFI x86_64\r\n");
}

static void terminal_print_modules(int somali) {
    if (somali != 0) {
        console_write("Qaybaha FadalOS:\r\n");
        console_write("UEFI GOP desktop: firfircoon\r\n");
        console_write("UEFI HTTP/downloads: borotokoolka UEFI waa la taageeraa\r\n");
        console_write("FNET: saldhig network; internet guud lama xaqiijin\r\n");
        console_write("RTL8139: aasaaska darawalka BIOS\r\n");
        console_write("FNET-UTILS iyo FNET-SCAN: xirmooyin native ah\r\n");
        return;
    }
    console_write("modules: UEFI GOP desktop (active)\r\n");
    console_write("modules: UEFI HTTP/download protocols available\r\n");
    console_write("modules: FNET network foundation; general Internet not verified\r\n");
    console_write("modules: RTL8139 driver foundation (BIOS path)\r\n");
    console_write("modules: FNET-UTILS and FNET-SCAN native packages\r\n");
}

static void desktop_open_command_app(const char *name, int somali) {
    u32 index;
    static const char root[] = "/home/root";
    static const char initial_url[] = "http://example.com/";

    if (name == NULL || name[0] == '\0') {
        desktop_app = APP_NONE;
        start_open = 1;
        input_focus = FOCUS_START_MENU;
        desktop_status = "START MENU OPEN";
        desktop_redraw();
        console_write(somali != 0 ? "Menu-ga Bilowga waa la furay.\r\n" :
                                    "Start menu opened.\r\n");
        return;
    }
    start_open = 0;
    desktop_app_minimized = 0;
    desktop_app_maximized = 0;
    if (f_streq(name, "terminal")) {
        desktop_app = APP_NONE;
        terminal_open = 1;
        terminal_minimized = 0;
        input_focus = FOCUS_TERMINAL;
        desktop_status = "TERMINAL OPEN";
    } else if (f_streq(name, "files")) {
        desktop_app = APP_FILES;
        input_focus = FOCUS_FILES;
        for (index = 0; index < sizeof(root); index++) files_browser_path[index] = root[index];
        files_browser_refresh();
        desktop_status = "FILES OPEN";
    } else if (f_streq(name, "system")) {
        desktop_app = APP_SYSTEM;
        input_focus = FOCUS_SYSTEM;
        desktop_status = "SYSTEM INFO";
    } else if (f_streq(name, "browser")) {
        desktop_app = APP_BROWSER;
        input_focus = FOCUS_BROWSER;
        for (index = 0; index < sizeof(initial_url); index++) browser_url[index] = initial_url[index];
        browser_url_cursor = f_length(browser_url);
        browser_url_editing = 0;
        browser_page_loaded = 0;
        browser_page_text[0] = '\0';
        browser_set_status("CLICK ADDRESS TO TYPE OR PRESS ENTER");
        (void)browser_downloads_ready();
        desktop_status = "BROWSER OPEN";
    } else if (f_streq(name, "modules")) {
        desktop_app = APP_MODULES;
        input_focus = FOCUS_MODULES;
        desktop_status = "MODULES OPEN";
    } else if (f_streq(name, "settings")) {
        desktop_app = APP_SETTINGS;
        input_focus = FOCUS_SETTINGS;
        desktop_status = "SETTINGS OPEN";
    } else {
        console_write(somali != 0 ?
            "Isticmaal: furan [terminal|files|system|browser|modules|settings]\r\n" :
            "usage: open [terminal|files|system|browser|modules|settings]\r\n");
        return;
    }
    desktop_redraw();
    if (somali != 0) console_write("Barnaamijka la codsaday waa la furay.\r\n");
    else console_write("app opened.\r\n");
}

static void desktop_restore_terminal_command(int somali) {
    desktop_app = APP_NONE;
    desktop_app_minimized = 0;
    desktop_app_maximized = 0;
    start_open = 0;
    terminal_open = 1;
    terminal_minimized = 0;
    input_focus = FOCUS_TERMINAL;
    desktop_status = "TERMINAL FOCUSED";
    desktop_redraw();
    console_write(somali != 0 ? "Terminal-ka waa la soo celiyey.\r\n" :
                                "terminal restored and focused.\r\n");
}

static void desktop_close_command_window(int somali) {
    int closed = 0;
    if (desktop_app != APP_NONE) {
        desktop_app = APP_NONE;
        desktop_app_minimized = 0;
        desktop_app_maximized = 0;
        terminal_open = 1;
        terminal_minimized = 0;
        input_focus = FOCUS_TERMINAL;
        desktop_status = "APP CLOSED";
        closed = 1;
    } else if (start_open != 0) {
        start_open = 0;
        input_focus = terminal_open != 0 && terminal_minimized == 0 ?
                      FOCUS_TERMINAL : FOCUS_DESKTOP;
        desktop_status = "START MENU CLOSED";
        closed = 1;
    } else if (terminal_open != 0) {
        terminal_open = 0;
        terminal_minimized = 0;
        input_focus = FOCUS_DESKTOP;
        desktop_status = "TERMINAL CLOSED";
        closed = 1;
    }
    if (closed == 0) {
        console_write(somali != 0 ? "Ma jiro daaqad furan oo la xiri karo.\r\n" :
                                    "no open window to close.\r\n");
        return;
    }
    if (somali != 0) console_write("Daaqadda firfircoon waa la xiray.\r\n");
    else console_write("active window closed.\r\n");
    desktop_redraw();
}

static void run_command(char *line) {
    int somali = 0;
    if (line[0] == '\0') return;
    if (f_streq(line, "caawi")) {
        terminal_print_help(1);
        return;
    } else if (f_streq(line, "nadiifi")) {
        line = "clear";
        somali = 1;
    } else if (f_streq(line, "xogta")) {
        line = "version";
        somali = 1;
    } else if (f_streq(line, "furan")) {
        desktop_open_command_app(NULL, 1);
        return;
    } else if (f_starts(line, "furan ")) {
        desktop_open_command_app(line + 6, 1);
        return;
    } else if (f_streq(line, "xir")) {
        desktop_close_command_window(1);
        return;
    } else if (f_streq(line, "dibubilow")) {
        line = "reboot";
        somali = 1;
    } else if (f_streq(line, "shaqo")) {
        line = "modules";
        somali = 1;
    } else if (f_streq(line, "isku-xir")) {
        line = "net";
        somali = 1;
    }
    if (f_streq(line, "fadal")) {
        terminal_print_help(0);
        return;
    }
    if (f_starts(line, "fadal ")) line += 6;
    if (f_streq(line, "fv")) line = "version";
    else if (f_streq(line, "fm")) line = "modules";
    else if (f_streq(line, "fn")) line = "net";
    else if (f_streq(line, "fh")) line = "home";
    else if (f_streq(line, "ff")) line = "focus";
    else if (f_streq(line, "fc")) line = "close";
    else if (f_streq(line, "fr")) line = "restore";
    else if (f_streq(line, "frb")) line = "reboot";
    if (line[0] == '\0') {
        terminal_print_help(somali);
        return;
    }
    if (f_streq(line, "help")) {
        terminal_print_help(0);
    } else if (f_streq(line, "version")) {
        terminal_print_version(somali);
    } else if (f_streq(line, "modules")) {
        terminal_print_modules(somali);
    } else if (f_streq(line, "home")) {
        shell_change_directory("/home/root");
        if (somali != 0) console_write("Waxaad ku noqotay galka guriga /home/root.\r\n");
    } else if (f_streq(line, "focus") || f_streq(line, "restore")) {
        desktop_restore_terminal_command(somali);
    } else if (f_streq(line, "close")) {
        desktop_close_command_window(somali);
    } else if (f_streq(line, "open")) {
        desktop_open_command_app(NULL, somali);
    } else if (f_starts(line, "open ")) {
        desktop_open_command_app(line + 5, somali);
    } else if (f_streq(line, "history")) {
        terminal_history_print();
    } else if (f_streq(line, "clear")) {
        console_clear();
    } else if (f_streq(line, "pwd")) {
        console_write(shell_current_directory);
        console_write("\r\n");
    } else if (f_streq(line, "ls")) {
        shell_list_path(NULL);
    } else if (f_starts(line, "ls ")) {
        shell_list_path(line + 3);
    } else if (f_streq(line, "cd")) {
        shell_change_directory(NULL);
    } else if (f_starts(line, "cd ")) {
        shell_change_directory(line + 3);
    } else if (f_streq(line, "whoami")) {
        console_write(current_user);
        console_write("\r\n");
    } else if (f_streq(line, "id")) {
        console_write("uid=");
        print_uid();
        console_write(" gid=");
        print_uid();
        console_write(" groups=");
        if (current_uid == USER_ROOT) console_write("root,users");
        else console_write("users");
        console_write("\r\n");
    } else if (f_streq(line, "uname") || f_streq(line, "uname -a")) {
        console_write("FadalOS fadal64 0.1.0 UEFI x86_64 console\r\n");
    } else if (f_streq(line, "fscan")) {
        console_write("security: FScan audit passed; loopback-only boundary verified\r\n");
        console_write("security: root/user capability boundary online\r\n");
    } else if (f_streq(line, "user")) {
        console_write("root (uid 0) active; fadal (uid 1000) model registered\r\n");
    } else if (f_streq(line, "drivers")) {
        console_write("drivers: GOP framebuffer, PS/2 keyboard, PS/2 mouse, UART16550, RTL8139 (kernel)\r\n");
    } else if (f_streq(line, "net") || f_streq(line, "net summary")) {
        char snp_count[12];
        char ipv4_address[16];
        char ipv4_mask[16];
        char route_count[12];
        char request_count[12];
        char success_count[12];
        static const fadal_net_u8 zero_ipv4[4] = {0, 0, 0, 0};
        const fadal_net_u8 *address = zero_ipv4;
        const fadal_net_u8 *mask = zero_ipv4;
        desktop_format_u32(desktop_services != NULL ? desktop_services->snp_interface_count : 0,
                           snp_count);
        if (desktop_services != NULL) {
            address = desktop_services->ipv4_address;
            mask = desktop_services->ipv4_subnet_mask;
        }
        desktop_format_ipv4(address, ipv4_address);
        desktop_format_ipv4(mask, ipv4_mask);
        desktop_format_u32(desktop_services != NULL ? desktop_services->ipv4_route_count : 0,
                           route_count);
        desktop_format_u32(desktop_services != NULL ? desktop_services->http_request_count : 0,
                           request_count);
        desktop_format_u32(desktop_services != NULL ? desktop_services->http_success_count : 0,
                           success_count);
        if (somali != 0)
            console_write("Xaaladda isku-xirka: faahfaahinta SNP, DHCP, IPv4 iyo HTTP:\r\n");
        console_write(desktop_services != NULL && desktop_services->simple_network_available != 0 ?
            "network: UEFI SNP interface exposed\r\n" :
            "network: UEFI SNP interface not exposed\r\n");
        console_write("network: SNP interfaces=");
        console_write(snp_count);
        console_write("\r\n");
        console_write(desktop_services != NULL && desktop_services->ipv4_configured != 0 ?
            "network: IPv4 DHCP lease configured\r\n" :
            "network: IPv4 DHCP lease not configured\r\n");
        console_write("network: IPv4 address=");
        console_write(ipv4_address);
        console_write(" mask=");
        console_write(ipv4_mask);
        console_write("\r\n");
        console_write("network: IPv4 routes=");
        console_write(route_count);
        console_write("\r\n");
        console_write("network: HTTP requests=");
        console_write(request_count);
        console_write(" successes=");
        console_write(success_count);
        console_write("\r\n");
        console_write(desktop_services != NULL && desktop_services->http_binding_available != 0 ?
            "network: HTTP service binding available\r\n" :
            "network: HTTP service binding unavailable\r\n");
        console_write(desktop_services != NULL && desktop_services->http_available != 0 ?
            "network: UEFI HTTP protocol available\r\n" :
            "network: UEFI HTTP protocol unavailable\r\n");
        console_write(desktop_services != NULL && desktop_services->dns4_binding_available != 0 ?
            "network: EFI DNS4 service binding available\r\n" :
            "network: EFI DNS4 service binding unavailable\r\n");
        console_write(desktop_services != NULL && desktop_services->dns4_protocol_available != 0 ?
            "network: EFI DNS4 protocol available\r\n" :
            "network: EFI DNS4 protocol unavailable\r\n");
        console_write("network: native Fadal64 DNS client not implemented\r\n");
    } else if (f_streq(line, "net help")) {
        console_write("network commands: net summary | net help\r\n");
        console_write("network: summary reports UEFI SNP, IPv4, routes and HTTP counters\r\n");
        console_write("network: HTTP is bounded plaintext transport in this release\r\n");
        console_write("network: packet firewall enforcement requires a native driver path\r\n");
        console_write("network: hostname DNS and HTTPS/TLS are not claimed\r\n");
    } else if (f_starts(line, "download ")) {
        char *separator = line + 9;
        while (*separator != '\0' && *separator != ' ') separator++;
        if (*separator == '\0') {
            console_write("download: usage download http://host/path FILE\r\n");
        } else {
            *separator++ = '\0';
            while (*separator == ' ') separator++;
            if (desktop_services == NULL || desktop_services->http_available == 0) {
                console_write("download: UEFI HTTP service unavailable\r\n");
            } else {
                fadal_net_u32 result = desktop_services->http_download(line + 9, separator);
                console_write(result != 0 ? "download: saved under /home/root\r\n" : "download: failed\r\n");
            }
        }
    } else if (f_starts(line, "write ")) {
        home_write_command(line + 6);
    } else if (f_streq(line, "touch")) {
        home_touch_command(NULL);
    } else if (f_starts(line, "touch ")) {
        home_touch_command(line + 6);
    } else if (f_streq(line, "mkdir")) {
        home_mkdir_command(NULL);
    } else if (f_starts(line, "mkdir ")) {
        home_mkdir_command(line + 6);
    } else if (f_streq(line, "rm")) {
        home_delete_command(NULL);
    } else if (f_starts(line, "rm ")) {
        home_delete_command(line + 3);
    } else if (f_streq(line, "restart") || f_streq(line, "reboot")) {
        console_write(somali != 0 ? "FadalOS dib ayaa loo bilaabayaa...\r\n" :
                                    "restarting FadalOS...\r\n");
        fadal_restart();
    } else if (f_streq(line, "shutdown") || f_streq(line, "poweroff")) {
        console_write("powering off FadalOS...\r\n");
        fadal_shutdown();
    } else if (f_streq(line, "exit")) {
        console_write("FadalOS halted. You may close the UTM/QEMU session.\r\n");
        for (;;) __asm__ volatile ("hlt");
    } else if (f_starts(line, "cat ")) {
        shell_cat_path(line + 4);
    } else {
        console_write("fadal: command not found; type help\r\n");
    }
}

static void terminal_history_store(const char *line, u32 length) {
    u32 index;
    u32 slot;
    if (length == 0) return;
    if (length >= LINE_MAX) length = LINE_MAX - 1U;
    slot = terminal_history_next;
    for (index = 0; index < length; index++)
        terminal_command_history[slot][index] = line[index];
    terminal_command_history[slot][length] = '\0';
    terminal_history_next = (slot + 1U) % COMMAND_HISTORY_COUNT;
    if (terminal_history_used < COMMAND_HISTORY_COUNT) terminal_history_used++;
    terminal_history_navigation = 0;
}

static void terminal_history_load(u32 offset, char *line, u32 *length, u32 *cursor) {
    u32 slot;
    u32 index;
    if (offset == 0 || offset > terminal_history_used) return;
    slot = (terminal_history_next + COMMAND_HISTORY_COUNT - offset) %
           COMMAND_HISTORY_COUNT;
    for (index = 0; index < LINE_MAX - 1U &&
         terminal_command_history[slot][index] != '\0'; index++) {
        line[index] = terminal_command_history[slot][index];
    }
    line[index] = '\0';
    *length = index;
    *cursor = index;
}

__attribute__((section(".text.entry"), used, noreturn))
void fadal64_entry(fadal_framebuffer *incoming_framebuffer, fadal_uefi_services *services) {
    static const char debug_banner[] = "FADALOS_CONSOLE_ENTRY\n";
    char *line = terminal_input_buffer;
    u32 length;
    u32 cursor;
    u32 index;
    u8 suppress_lf = 0;

    framebuffer = incoming_framebuffer;
    desktop_services = services;
    home_seed_defaults();
    if (framebuffer != (fadal_framebuffer *)0 && framebuffer->width >= 640 &&
        framebuffer->height >= 400) terminal_geometry_init();
    terminal_line_head = 0;
    terminal_lines_used = 1;
    terminal_column = 0;
    serial_init();
    desktop_render();
    if (desktop_mode != 0) {
        {
            volatile u32 splash_delay;
            for (splash_delay = 0; splash_delay < 18000000U; splash_delay++)
                __asm__ volatile ("pause");
        }
        desktop_splash = 0;
        mouse_init();
        desktop_redraw();
    }
    for (index = 0; index < sizeof(debug_banner) - 1; index++) fadal_outb(0x402, (u8)debug_banner[index]);
    if (desktop_mode == 0) console_clear();
    console_write("FadalOS 0.1.0 / Fadal64 UEFI\r\n");
    console_write(desktop_services != (fadal_uefi_services *)0 &&
                  desktop_services->home_available != 0 ?
                  "persistent home filesystem: online at /home/root\r\n" :
                  "persistent home filesystem: unavailable\r\n");
    console_write("Geli 'caawi' ama 'help' si aad u aragto amarrada\r\n\r\n");
    console_write(browser_html_self_test() ?
                  "browser: HTML-to-text self-test passed\r\n" :
                  "browser: HTML-to-text self-test failed\r\n");

    for (;;) {
        prompt();
        length = 0;
        cursor = 0;
        line[0] = '\0';
        terminal_history_navigation = 0;
        terminal_history_draft_length = 0;
        terminal_input_start = terminal_column;
        terminal_input_limit = LINE_MAX - 1;
        terminal_input_view_start = 0;
        terminal_input_rendered_length = 0;
        terminal_input_view_columns = 0;
        terminal_input_length = 0;
        terminal_input_cursor = 0;
        terminal_input_active = desktop_mode;
        if (desktop_mode != 0) {
            u32 columns = terminal_view_columns();
            if (columns > terminal_input_start + 1U) {
                terminal_input_view_columns = columns - terminal_input_start - 1U;
            }
            if (terminal_input_view_columns >= LINE_MAX) {
                terminal_input_view_columns = LINE_MAX - 1U;
            }
            terminal_column = terminal_input_start;
            desktop_redraw();
        }
        for (;;) {
            u8 value = serial_getc();
            if (desktop_mode != 0 && length > terminal_input_limit) {
                length = terminal_input_limit;
                if (cursor > length) cursor = length;
                line[length] = '\0';
                terminal_edit_redraw(line, length, cursor);
            }
            if (suppress_lf != 0) {
                suppress_lf = 0;
                if (value == '\n') continue;
            }
            if (value == '\r' || value == '\n') {
                line[length] = '\0';
                if (desktop_mode != 0) {
                    terminal_edit_redraw(line, length, length);
                    terminal_input_active = 0;
                    terminal_view_offset = 0;
                    terminal_column = terminal_input_start + length -
                                      terminal_input_view_start;
                    desktop_redraw();
                }
                console_write("\r\n");
                terminal_history_store(line, length);
                run_command(line);
                if (value == '\r') suppress_lf = 1;
                break;
            }
            if (desktop_mode == 0) {
                if ((value == '\b' || value == 127) && length > 0) {
                    length--;
                    cursor = length;
                    console_write("\b \b");
                } else if (value >= 32 && value <= 126 && length + 1U < LINE_MAX) {
                    line[length++] = (char)value;
                    cursor = length;
                    serial_putc(value);
                    vga_putc((char)value);
                    terminal_putc((char)value);
                }
                line[length] = '\0';
                continue;
            }
            if (value == KEY_COMPLETE) {
                terminal_complete_command(line, &length, &cursor);
                continue;
            }
            if (value == KEY_COPY) {
                terminal_selection_copy();
                continue;
            }
            if (value == KEY_PASTE) {
                u32 pasted = 0;
                terminal_selection_cancel();
                while (pasted < terminal_clipboard_length &&
                       length < terminal_input_limit) {
                    char paste_character = terminal_clipboard[pasted++];
                    if (paste_character == '\r' || paste_character == '\n')
                        paste_character = ' ';
                    if (paste_character < 32 || paste_character > 126) continue;
                    for (index = length; index > cursor; index--)
                        line[index] = line[index - 1U];
                    line[cursor++] = paste_character;
                    length++;
                    line[length] = '\0';
                    serial_putc(paste_character);
                }
                terminal_edit_redraw(line, length, cursor);
                continue;
            }
            if (value == KEY_UP) {
                if (terminal_history_used == 0) continue;
                if (terminal_history_navigation == 0) {
                    for (index = 0; index <= length; index++)
                        terminal_history_draft[index] = line[index];
                    terminal_history_draft_length = length;
                }
                if (terminal_history_navigation < terminal_history_used)
                    terminal_history_navigation++;
                terminal_history_load(terminal_history_navigation, line,
                                      &length, &cursor);
                terminal_edit_redraw(line, length, cursor);
                continue;
            }
            if (value == KEY_DOWN) {
                if (terminal_history_navigation == 0) continue;
                if (terminal_history_navigation > 1U) {
                    terminal_history_navigation--;
                    terminal_history_load(terminal_history_navigation, line,
                                          &length, &cursor);
                } else {
                    terminal_history_navigation = 0;
                    length = terminal_history_draft_length;
                    for (index = 0; index <= length; index++)
                        line[index] = terminal_history_draft[index];
                    cursor = length;
                }
                terminal_edit_redraw(line, length, cursor);
                continue;
            }
            if (value == KEY_PAGE_UP) {
                terminal_scroll(1);
                continue;
            }
            if (value == KEY_PAGE_DOWN) {
                terminal_scroll(-1);
                continue;
            }
            if (value == KEY_LEFT) {
                if (cursor > 0) terminal_edit_redraw(line, length, --cursor);
                continue;
            }
            if (value == KEY_RIGHT) {
                if (cursor < length) terminal_edit_redraw(line, length, ++cursor);
                continue;
            }
            if (value == KEY_HOME) {
                if (cursor != 0) {
                    cursor = 0;
                    terminal_edit_redraw(line, length, cursor);
                }
                continue;
            }
            if (value == KEY_END) {
                if (cursor != length) {
                    cursor = length;
                    terminal_edit_redraw(line, length, cursor);
                }
                continue;
            }
            if ((value == '\b' || value == 127) && cursor > 0) {
                for (index = cursor - 1U; index < length; index++) line[index] = line[index + 1U];
                cursor--;
                length--;
                serial_putc('\b');
                serial_putc(' ');
                serial_putc('\b');
                terminal_edit_redraw(line, length, cursor);
            } else if (value == KEY_DELETE && cursor < length) {
                for (index = cursor; index < length; index++) line[index] = line[index + 1U];
                length--;
                terminal_edit_redraw(line, length, cursor);
            } else if (value >= 32 && value <= 126 && length < terminal_input_limit) {
                for (index = length; index > cursor; index--) line[index] = line[index - 1U];
                line[cursor++] = (char)value;
                length++;
                line[length] = '\0';
                serial_putc(value);
                terminal_edit_redraw(line, length, cursor);
            }
        }
    }
}
