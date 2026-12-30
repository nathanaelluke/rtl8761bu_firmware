#ifndef RTL8761BU_ROM_API_H
#define RTL8761BU_ROM_API_H

#include <stdint.h>

/* Set -DRTL_DEBUG_LOG=1 to retain Realtek internal ring-buffer debug logs. */
#ifndef RTL_DEBUG_LOG
#define RTL_DEBUG_LOG 0
#endif

typedef uint32_t (*rom_fn_t)();

#define rom_80000821(...) (((rom_fn_t)0x80000821u)(__VA_ARGS__))
#define rom_800009c1(...) (((rom_fn_t)0x800009c1u)(__VA_ARGS__))
extern uint32_t rom_800066fd();
#define rom_80007af1(...) (((rom_fn_t)0x80007af1u)(__VA_ARGS__))
#define rom_800083ed(...) (((rom_fn_t)0x800083edu)(__VA_ARGS__))
extern uint32_t rom_80009104();
extern uint32_t rom_80009120();
extern uint32_t rom_800092e4();
extern uint32_t rom_80009681();
#define rom_80009695(...) (((rom_fn_t)0x80009695u)(__VA_ARGS__))
#define rom_800096d5(...) (((rom_fn_t)0x800096d5u)(__VA_ARGS__))
extern uint32_t rom_800098d9();
#define rom_80009a05(...) (((rom_fn_t)0x80009a05u)(__VA_ARGS__))
extern uint32_t rom_80009a31();
extern uint32_t rom_80009a6d();
extern uint32_t rom_80009ac9();
extern uint32_t rom_80009b1d();
#define rom_80009b7d(...) (((rom_fn_t)0x80009b7du)(__VA_ARGS__))
extern uint32_t rom_80009b8d();
#define rom_8000aa65(...) (((rom_fn_t)0x8000aa65u)(__VA_ARGS__))
extern uint32_t rom_8000b821();
#define rom_8000bd55(...) (((rom_fn_t)0x8000bd55u)(__VA_ARGS__))
#define rom_8000c3f5(...) (((rom_fn_t)0x8000c3f5u)(__VA_ARGS__))
extern uint32_t rom_8000e85d();
extern uint32_t rom_8000e98d();
#define rom_8000fd39(...) (((rom_fn_t)0x8000fd39u)(__VA_ARGS__))
extern uint32_t rom_8001136d();
extern uint32_t rom_8001139d();
extern uint32_t rom_80011511();
extern uint32_t rom_80011585();
extern uint32_t rom_800115c9();
extern uint32_t rom_80011609();
#define rom_800117a5(...) (((rom_fn_t)0x800117a5u)(__VA_ARGS__))
#define rom_8001189d(...) (((rom_fn_t)0x8001189du)(__VA_ARGS__))
#define rom_80011a75(...) (((rom_fn_t)0x80011a75u)(__VA_ARGS__))
extern uint32_t rom_80011b6d();
#define rom_800122b9(...) (((rom_fn_t)0x800122b9u)(__VA_ARGS__))
#define rom_80012659(...) (((rom_fn_t)0x80012659u)(__VA_ARGS__))
#define rom_800138cd(...) (((rom_fn_t)0x800138cdu)(__VA_ARGS__))
#define rom_80013bcd(...) (((rom_fn_t)0x80013bcdu)(__VA_ARGS__))
extern uint32_t rom_80013be5();
extern uint32_t rom_80013c0d();
#define rom_80013ced(...) (((rom_fn_t)0x80013cedu)(__VA_ARGS__))
#define rom_80014291(...) (((rom_fn_t)0x80014291u)(__VA_ARGS__))
#define rom_800142f9(...) (((rom_fn_t)0x800142f9u)(__VA_ARGS__))
#define rom_8001acd9(...) (((rom_fn_t)0x8001acd9u)(__VA_ARGS__))
#define rom_8001cd75(...) (((rom_fn_t)0x8001cd75u)(__VA_ARGS__))
extern uint32_t rom_8001d071();
extern uint32_t rom_8001d4a1();
#define rom_8001d5b5(...) (((rom_fn_t)0x8001d5b5u)(__VA_ARGS__))
extern uint32_t rom_8001da0d();
#define rom_8001dc11(...) (((rom_fn_t)0x8001dc11u)(__VA_ARGS__))
extern uint32_t rom_8001e5d9();
#define rom_80020bed(...) (((rom_fn_t)0x80020bedu)(__VA_ARGS__))
#define rom_800213d1(...) (((rom_fn_t)0x800213d1u)(__VA_ARGS__))
#define rom_800214f5(...) (((rom_fn_t)0x800214f5u)(__VA_ARGS__))
#define rom_8002155d(...) (((rom_fn_t)0x8002155du)(__VA_ARGS__))
#define rom_80024ca5(...) (((rom_fn_t)0x80024ca5u)(__VA_ARGS__))
#define rom_8002b921(...) (((rom_fn_t)0x8002b921u)(__VA_ARGS__))
#define rom_8002bae1(...) (((rom_fn_t)0x8002bae1u)(__VA_ARGS__))
#define rom_8002ef19(...) (((rom_fn_t)0x8002ef19u)(__VA_ARGS__))
#define rom_8002ef49(...) (((rom_fn_t)0x8002ef49u)(__VA_ARGS__))
#define rom_8002fea1(...) (((rom_fn_t)0x8002fea1u)(__VA_ARGS__))
extern uint32_t rom_800335f1();
#define rom_80033631(...) (((rom_fn_t)0x80033631u)(__VA_ARGS__))
#define rom_80034a25(...) (((rom_fn_t)0x80034a25u)(__VA_ARGS__))
#define rom_80035069(...) (((rom_fn_t)0x80035069u)(__VA_ARGS__))
#define rom_800361e5(...) (((rom_fn_t)0x800361e5u)(__VA_ARGS__))
#define rom_800362b5(...) (((rom_fn_t)0x800362b5u)(__VA_ARGS__))
#define rom_80036421(...) (((rom_fn_t)0x80036421u)(__VA_ARGS__))
extern uint32_t rom_80036df9();
extern uint32_t rom_8003894d();
extern uint32_t rom_80038f6d();
#define rom_80039175(...) (((rom_fn_t)0x80039175u)(__VA_ARGS__))
#define rom_800393f9(...) (((rom_fn_t)0x800393f9u)(__VA_ARGS__))
#define rom_80039449(...) (((rom_fn_t)0x80039449u)(__VA_ARGS__))
#define rom_80039519(...) (((rom_fn_t)0x80039519u)(__VA_ARGS__))
#define rom_80039845(...) (((rom_fn_t)0x80039845u)(__VA_ARGS__))
#define rom_80039c99(...) (((rom_fn_t)0x80039c99u)(__VA_ARGS__))
#define rom_8003aa21(...) (((rom_fn_t)0x8003aa21u)(__VA_ARGS__))
#define rom_8003aa7d(...) (((rom_fn_t)0x8003aa7du)(__VA_ARGS__))
#define rom_8003b819(...) (((rom_fn_t)0x8003b819u)(__VA_ARGS__))
extern uint32_t rom_8003bbf1();
extern uint32_t rom_8003bd95();
extern uint32_t rom_8003ce51();
#define rom_8003d019(...) (((rom_fn_t)0x8003d019u)(__VA_ARGS__))
#define rom_8003f981(...) (((rom_fn_t)0x8003f981u)(__VA_ARGS__))
#define rom_800408ed(...) (((rom_fn_t)0x800408edu)(__VA_ARGS__))
extern uint32_t rom_80042189();
#define rom_80042421(...) (((rom_fn_t)0x80042421u)(__VA_ARGS__))
extern uint32_t rom_80042db9();
#define rom_80043039(...) (((rom_fn_t)0x80043039u)(__VA_ARGS__))
#define rom_8004310d(...) (((rom_fn_t)0x8004310du)(__VA_ARGS__))
#define rom_80043885(...) (((rom_fn_t)0x80043885u)(__VA_ARGS__))
#define rom_80043a61(...) (((rom_fn_t)0x80043a61u)(__VA_ARGS__))
extern uint32_t rom_80044565();
extern uint32_t rom_80044589();
#define rom_80045855(...) (((rom_fn_t)0x80045855u)(__VA_ARGS__))
#define rom_800458dd(...) (((rom_fn_t)0x800458ddu)(__VA_ARGS__))
#define rom_80046621(...) (((rom_fn_t)0x80046621u)(__VA_ARGS__))
#define rom_80046ce9(...) (((rom_fn_t)0x80046ce9u)(__VA_ARGS__))
#define rom_80047c51(...) (((rom_fn_t)0x80047c51u)(__VA_ARGS__))
#define rom_80049551(...) (((rom_fn_t)0x80049551u)(__VA_ARGS__))
#define rom_8004ca7d(...) (((rom_fn_t)0x8004ca7du)(__VA_ARGS__))
#define rom_8004cb49(...) (((rom_fn_t)0x8004cb49u)(__VA_ARGS__))
#define rom_8004d8b9(...) (((rom_fn_t)0x8004d8b9u)(__VA_ARGS__))
extern uint32_t rom_8004e2d1();
#define rom_8004e809(...) (((rom_fn_t)0x8004e809u)(__VA_ARGS__))
#define rom_8004f241(...) (((rom_fn_t)0x8004f241u)(__VA_ARGS__))
#define rom_8004f25d(...) (((rom_fn_t)0x8004f25du)(__VA_ARGS__))
#define rom_8004f375(...) (((rom_fn_t)0x8004f375u)(__VA_ARGS__))
extern uint32_t rom_8004f999();
#define rom_8004faf5(...) (((rom_fn_t)0x8004faf5u)(__VA_ARGS__))
#define rom_80050305(...) (((rom_fn_t)0x80050305u)(__VA_ARGS__))
#define rom_80050b2d(...) (((rom_fn_t)0x80050b2du)(__VA_ARGS__))
#define rom_80050ff9(...) (((rom_fn_t)0x80050ff9u)(__VA_ARGS__))
#define rom_80051125(...) (((rom_fn_t)0x80051125u)(__VA_ARGS__))
extern uint32_t rom_800511b9();
#define rom_800512a5(...) (((rom_fn_t)0x800512a5u)(__VA_ARGS__))
#define rom_800519d9(...) (((rom_fn_t)0x800519d9u)(__VA_ARGS__))
#define rom_80052c1d(...) (((rom_fn_t)0x80052c1du)(__VA_ARGS__))
#define rom_80055205(...) (((rom_fn_t)0x80055205u)(__VA_ARGS__))
extern uint32_t rom_80055ddd();
extern uint32_t rom_80055e51();
#define rom_8005615d(...) (((rom_fn_t)0x8005615du)(__VA_ARGS__))
#define rom_80056291(...) (((rom_fn_t)0x80056291u)(__VA_ARGS__))
extern uint32_t rom_80056609();
extern uint32_t rom_80056661();
#define rom_800566f9(...) (((rom_fn_t)0x800566f9u)(__VA_ARGS__))
#define rom_80056735(...) (((rom_fn_t)0x80056735u)(__VA_ARGS__))
#define rom_80056989(...) (((rom_fn_t)0x80056989u)(__VA_ARGS__))
extern uint32_t rom_800572d9();
#define rom_8005770d(...) (((rom_fn_t)0x8005770du)(__VA_ARGS__))
#define rom_8005af8d(...) (((rom_fn_t)0x8005af8du)(__VA_ARGS__))
#define rom_8005b9d9(...) (((rom_fn_t)0x8005b9d9u)(__VA_ARGS__))
#define rom_8005bea9(...) (((rom_fn_t)0x8005bea9u)(__VA_ARGS__))
#define rom_8005c961(...) (((rom_fn_t)0x8005c961u)(__VA_ARGS__))
extern uint32_t rom_8005ca01();
extern uint32_t rom_8005d26d();
#define rom_8005e0b1(...) (((rom_fn_t)0x8005e0b1u)(__VA_ARGS__))
extern uint32_t rom_8005e23d();
#define rom_8005e7fd(...) (((rom_fn_t)0x8005e7fdu)(__VA_ARGS__))
#define rom_800605a9(...) (((rom_fn_t)0x800605a9u)(__VA_ARGS__))
#define rom_80060709(...) (((rom_fn_t)0x80060709u)(__VA_ARGS__))
#define rom_80060741(...) (((rom_fn_t)0x80060741u)(__VA_ARGS__))
#define rom_80060cfd(...) (((rom_fn_t)0x80060cfdu)(__VA_ARGS__))
#define rom_80060d0d(...) (((rom_fn_t)0x80060d0du)(__VA_ARGS__))
#define rom_80060dd9(...) (((rom_fn_t)0x80060dd9u)(__VA_ARGS__))
#define rom_800611e5(...) (((rom_fn_t)0x800611e5u)(__VA_ARGS__))
#define rom_80063225(...) (((rom_fn_t)0x80063225u)(__VA_ARGS__))
#define rom_80063365(...) (((rom_fn_t)0x80063365u)(__VA_ARGS__))
#define rom_80063f71(...) (((rom_fn_t)0x80063f71u)(__VA_ARGS__))
extern uint32_t rom_800642e9();
#define rom_80064321(...) (((rom_fn_t)0x80064321u)(__VA_ARGS__))
#define rom_800643a1(...) (((rom_fn_t)0x800643a1u)(__VA_ARGS__))
#define rom_80064445(...) (((rom_fn_t)0x80064445u)(__VA_ARGS__))
extern uint32_t rom_800645a1();
#define rom_80066c3d(...) (((rom_fn_t)0x80066c3du)(__VA_ARGS__))
#define rom_80066e69(...) (((rom_fn_t)0x80066e69u)(__VA_ARGS__))
#define rom_8006ae21(...) (((rom_fn_t)0x8006ae21u)(__VA_ARGS__))
#define rom_80071635(...) (((rom_fn_t)0x80071635u)(__VA_ARGS__))
#define rom_80071b85(...) (((rom_fn_t)0x80071b85u)(__VA_ARGS__))
#define rom_80072405(...) (((rom_fn_t)0x80072405u)(__VA_ARGS__))
#define rom_80073b09(...) (((rom_fn_t)0x80073b09u)(__VA_ARGS__))
#define rom_80073b75(...) (((rom_fn_t)0x80073b75u)(__VA_ARGS__))
#if RTL_DEBUG_LOG
extern uint32_t rom_80074fa9();
#else
#define rom_80074fa9(...) ((void)0)
#endif
#define rom_80076051(...) (((rom_fn_t)0x80076051u)(__VA_ARGS__))
#define rom_80077929(...) (((rom_fn_t)0x80077929u)(__VA_ARGS__))
#define rom_80077989(...) (((rom_fn_t)0x80077989u)(__VA_ARGS__))
#define rom_800779a9(...) (((rom_fn_t)0x800779a9u)(__VA_ARGS__))
#define rom_800779d1(...) (((rom_fn_t)0x800779d1u)(__VA_ARGS__))
#define rom_80077ac5(...) (((rom_fn_t)0x80077ac5u)(__VA_ARGS__))
extern uint32_t rom_80077b05();
#define rom_80077b2d(...) (((rom_fn_t)0x80077b2du)(__VA_ARGS__))
#define rom_800789c1(...) (((rom_fn_t)0x800789c1u)(__VA_ARGS__))
extern uint32_t rom_80078a45();
#define rom_80078fdd(...) (((rom_fn_t)0x80078fddu)(__VA_ARGS__))

/* Read-only constant tables residing in mask ROM */
extern const uint8_t rom_data_8007abd8[];
extern const uint8_t rom_data_8007acf0[];
extern const uint8_t rom_data_8007acfc[];

#endif /* RTL8761BU_ROM_API_H */
