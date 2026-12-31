# LOST LEGACY (ชื่อชั่วคราว)

เกมจำลองชีวิตในโรงเรียนสำหรับ PS2 (homebrew) บนเอนจิน [Tyra](https://github.com/h4570/tyra)
ดูแนวทางใน [docs/DESIGN.md](docs/DESIGN.md)

## เล่น
ดาวน์โหลด artifact `lost-legacy` จาก GitHub Actions แล้วเปิด `lostlegacy.elf` ใน PCSX2

## Build เอง
ต้องมี Linux x86-64, ps2dev v2.0.0 และไลบรารี 32 บิต (ดู `.github/workflows/build.yml`)

```
make test                 # ทดสอบระบบจำลอง ไม่ต้องมีเครื่องมือ PS2
./tools/setup-tyra.sh
export PATH="$PWD/vclpp:$PATH"
make engine
make
```
