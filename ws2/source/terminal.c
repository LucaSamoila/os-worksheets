#include "source/terminal.h"
#include "drivers/frame_buffer.h"
#include "drivers/input.h"
#include "drivers/hardware_interrupt_enabler.h"

#define LINE_SIZE 128
#define PROMPT "myos> "
#define OS_VERSION "0.1"

struct command {
    const char *name;
    void (*function)(char *args);
    const char *description;
};

static void cmd_help(char *args);
static void cmd_echo(char *args);
static void cmd_clear(char *args);
static void cmd_version(char *args);
static void cmd_shutdown(char *args);

static const struct command commands[] = {
    {"help", cmd_help, "show the available commands"},
    {"echo", cmd_echo, "print the text that follows the command"},
    {"clear", cmd_clear, "clear the screen"},
    {"version", cmd_version, "show the OS version"},
    {"shutdown", cmd_shutdown, "halt the system"}
};

#define COMMAND_COUNT ((u32int) (sizeof(commands) / sizeof(commands[0])))

static int str_equal(const char *a, const char *b)
{
    while (*a != '\0' && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

static void cmd_help(__attribute__((unused)) char *args)
{
    u32int i;

    fb_write("Available commands:\n");
    for (i = 0; i < COMMAND_COUNT; i++) {
        fb_write("  ");
        fb_write(commands[i].name);
        fb_write(" - ");
        fb_write(commands[i].description);
        fb_write("\n");
    }
}

static void cmd_echo(char *args)
{
    fb_write(args);
    fb_write("\n");
}

static void cmd_clear(__attribute__((unused)) char *args)
{
    fb_clear();
}

static void cmd_version(__attribute__((unused)) char *args)
{
    fb_write("myos version " OS_VERSION "\n");
}

static void cmd_shutdown(__attribute__((unused)) char *args)
{
    fb_write("Shutting down...\n");
    fb_write("It is now safe to power off the machine.\n");
    disable_hardware_interrupts();
    while (1) {
        __asm__ volatile ("hlt");
    }
}

static void execute(char *line)
{
    char *args;
    u32int i;

    while (*line == ' ') {
        line++;
    }
    if (*line == '\0') {
        return;
    }

    args = line;
    while (*args != '\0' && *args != ' ') {
        args++;
    }
    if (*args == ' ') {
        *args = '\0';
        args++;
        while (*args == ' ') {
            args++;
        }
    }

    for (i = 0; i < COMMAND_COUNT; i++) {
        if (str_equal(line, commands[i].name)) {
            commands[i].function(args);
            return;
        }
    }

    fb_set_color(FB_LIGHT_RED, FB_BLACK);
    fb_write("Unknown command: ");
    fb_write(line);
    fb_write("\nType 'help' to see the available commands.\n");
    fb_set_color(FB_LIGHT_GREY, FB_BLACK);
}

void terminal_run(void)
{
    char line[LINE_SIZE];

    fb_write("Welcome to myos. Type 'help' for a list of commands.\n\n");

    while (1) {
        fb_set_color(FB_LIGHT_GREEN, FB_BLACK);
        fb_write(PROMPT);
        fb_set_color(FB_LIGHT_GREY, FB_BLACK);
        readline(line, LINE_SIZE);
        execute(line);
    }
}
