# mini-talk

A client and a server that pass a string from one process to another using UNIX signals. Each bit is one signal: `SIGUSR1` for `1` and `SIGUSR2` for `0`. A 42 Abu Dhabi project by Sandy Abasman.

## How it works

`server` takes no arguments. It prints a line of the form `PID: <pid>`, handles `SIGUSR1` and `SIGUSR2` with `signal`, and waits in `pause`. It keeps running until it is stopped. Any other argument count prints `Wrong number of arguments : ./server` to stderr. `server.bonus.c` prints that same line.

The handler keeps a byte in a `static` character. `SIGUSR1` shifts in a `1` and `SIGUSR2` shifts in a `0`. After eight signals it writes that byte to stdout with `ft_putchar_fd` and starts the next byte. The client sends the most significant bit first and waits 150 microseconds (`usleep(150)`) after every signal. The message is followed by a `'\0'` byte, sent the same way. `ft_putchar_fd` writes that null byte too; a terminal shows nothing for it.

`client` takes the server PID and the message as one argument:

```bash
./client <pid> "message"
```

The PID is accepted when every character is a digit (`isdigit`). Otherwise `client.c` prints `Error: Invalid PID Format` to stderr and returns. `client.bonus.c` prints the same line and still sends. Each byte, including the final `'\0'`, goes out as eight `kill` calls. If `kill` returns `-1`, the client prints `Kill function failed to connect. Check PID.` and exits with status 1. The wrong number of arguments prints `Wrong number of arguments : ./client 'pid' 'text'` to stderr. The bonus client prints that same line.

### Bonus

`server.bonus.c` registers the receiver with `sigaction` and `SA_SIGINFO`. When the reconstructed byte is `'\0'`, it waits 300 microseconds and sends `SIGUSR1` to the sender pid in `siginfo_t.si_pid`.

`client.bonus.c` sends the message the same way, stores `ft_strlen` of the text in the global `g_len` (the terminator is not included), installs a `SIGUSR1` handler, and waits in `pause`. The handler prints `Server received %d characters` with `ft_printf` and exits with status 1.

## Build

The Makefile compiles with `gcc -Wall -Wextra -Werror` and links `libft/libft.a`. It builds that archive with `make -C libft` before the programs.

| Target | What it does |
| --- | --- |
| `all` | Default. Builds `libft.a`, `client`, and `server` from `client.c` and `server.c`. |
| `bonus` | Builds `libft.a`, `client_bonus`, and `server_bonus` from `client_bonus.c` and `server_bonus.c`. |
| `clean` | Removes object files in `libft/`, plus `client.o`, `server.o`, `client_bonus.o`, and `server_bonus.o`. |
| `fclean` | Removes `libft` objects and `libft.a`, the root object files, and the binaries `client`, `server`, `client_bonus`, and `server_bonus`. |
| `re` | Runs `fclean`, then `all`. |
| `bonusre` | Runs `fclean`, then `bonus`. |
| `norm` | Runs `norminette -R CheckForbiddenSourceHeader` on the `.c` files in the repository root. |

`make` stops in `client.c`. The PID from `ft_atoi` is assigned to `PER`, which is not declared, and `send_data` is called with `pid`, which is never assigned. `server.c` itself compiles with the flags above.

`make bonus` stops looking for `client_bonus.c` and `server_bonus.c`. The bonus sources in the repository are `client.bonus.c` and `server.bonus.c`. `client.bonus.c` calls `ft_printf`, which `libft` does not define, and `main` in that file has no closing brace.

`make norm` needs `norminette` on `PATH`.

## Usage

The commands below are the interface written in the sources. `make` and `make bonus` stop before they write the binaries; see [Build](#build).

Start the server and leave it running:

```bash
make
./server
```

It prints `PID: <pid>`. In another terminal, pass that PID and the text as a single argument:

```bash
./client 4242 "Hello, world"
```

`4242` is only a stand-in for the PID the server printed. The characters are written on the server's stdout.

The bonus programs take the same arguments:

```bash
make bonus
./server_bonus
./client_bonus 4242 "Hello, world"
```

After the acknowledgement signal, the bonus client prints `Server received %d characters` and exits with status 1.

## Project structure

```
.
├── Makefile
├── README.md
├── client.c
├── client.bonus.c
├── server.c
├── server.bonus.c
└── libft/
    ├── Makefile
    ├── libft.h
    ├── libft.a
    └── ft_*.c
```

`libft/` is a local Libft: character, memory, string, and output helpers, plus linked-list sources. It also contains `libft.a` and object files. The talk programs call `ft_atoi`, `ft_strlen`, `ft_putchar_fd`, `ft_putstr_fd`, `ft_putendl_fd`, and `ft_putnbr_fd`. The root Makefile builds `libft` with its `all` rule, which archives the non-list objects. List objects come from `make bonus` inside `libft/`. The root Makefile invokes only the `all` rule.

## Tools

- C, compiled as `gcc -Wall -Wextra -Werror`
- POSIX signals: `kill`, `signal`, `sigaction`, `pause`, `getpid`, `usleep`, `SIGUSR1`, `SIGUSR2`
- GNU Make
- `norminette`, only for the `norm` target
