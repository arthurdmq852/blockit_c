# BlockIT (C version)
 
A tiny command-line tool that blocks a website by redirecting it to `127.0.0.1` via `/etc/hosts`.
 
## How it works
 
It appends a line to `/etc/hosts` mapping the domain you enter to `127.0.0.1`, so DNS resolution for that domain gets sent to your local machine instead of the real site. It then flushes the DNS cache (`resolvectl flush-caches`) so the block takes effect immediately.
 
## Requirements
 
- A Linux system using `systemd-resolved` (for `resolvectl flush-caches`)
- `gcc` or any C compiler
- `sudo` privileges (writing to `/etc/hosts` requires root)
## Build
 
```bash
gcc main.c -o blockit
```
 
## Usage
 
```bash
sudo ./blockit
```
 
You'll be prompted to enter the domain you want to block:
 
```
Enter the link of the website you want to block: example.com
 
The line 127.0.0.1 example.com has been added!
```
 
The tool then prints the current contents of `/etc/hosts` and flushes the DNS cache.
 
## Why `sudo ./blockit` and not `sudo` inside the code
 
`/etc/hosts` is owned by root, so writing to it requires elevated privileges. Rather than calling `sudo` from inside the program, the whole binary is run with `sudo` so the process itself has write access.

