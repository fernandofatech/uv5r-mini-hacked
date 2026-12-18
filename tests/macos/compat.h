/* Host tests on macOS: Mach-O section names need a "segment," part and at most 16 characters, and the radio's sources
 * name ELF sections (".ram2.cwtx", ".serialguard.state"). On the PC their place does not matter, so the attribute
 * becomes a no-op. A test that defines section() itself (tests/battery_full_host.c) keeps its own. Used only by
 * tests/macos/gcc. */
#ifdef __APPLE__
#define section(name) aligned(1)
#endif
