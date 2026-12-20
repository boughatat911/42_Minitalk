# Minitalk

A client and server that exchange text using only two Unix signals, `SIGUSR1` and `SIGUSR2`.

![C](https://img.shields.io/badge/C-00599C?logo=c&logoColor=white) ![Unix signals](https://img.shields.io/badge/Unix%20signals-333333?logo=linux&logoColor=white) ![1337](https://img.shields.io/badge/1337-42%20Network-000000?logo=42&logoColor=white)

## How it works

Each byte is sent as eight signals, most significant bit first. `SIGUSR2` means 1 and `SIGUSR1` means 0.

```mermaid
sequenceDiagram
    participant C as client
    participant S as server
    Note over S: prints its PID
    loop every bit of the message
        C->>S: SIGUSR1 or SIGUSR2
    end
    Note over S: rebuilds and prints each byte
```

The server uses `sigaction` with `SA_SIGINFO` to know which process sent a signal.

## Bonus

- The server confirms reception to the client
- Multi-byte UTF-8 characters are printed correctly

## Build and run

```bash
git clone https://github.com/boughatat911/42_Minitalk.git
cd 42_Minitalk
make                       # ./server and ./client
./server                   # terminal 1, prints the PID
./client <PID> "hello"     # terminal 2

make bonus                 # ./server_bonus and ./client_bonus
```

## Project structure

```
mandatory/    client and server
bonus/        with acknowledgement and UTF-8
ft_printf/    small printf used for output
```

## Author

[Naoufal Bougrine](https://github.com/boughatat911) ([nbougrin](https://profile.intra.42.fr/users/nbougrin))
