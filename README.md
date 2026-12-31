# BULLY 2: LOST LEGACY (PS2)

เกมจำลองชีวิตในโรงเรียนสำหรับ PS2 (homebrew) เป็นผลงานต้นฉบับที่ไม่เกี่ยวข้องกับ Rockstar Games และไม่ใช้โค้ดหรือทรัพยากรของ Rockstar

## ในโปรเจกต์
| ส่วน | ที่อยู่ | ไฟล์ที่ได้ |
| --- | --- | --- |
| ต้นแบบ 3D โรงเรียนมีชีวิต (Tyra) | `src/`, `include/` | `bin/lostlegacy.elf` |
| ต้นแบบ 2.5D เดิม (gsKit) | `legacy/` | `legacy/BULLY2.ELF` |

## เล่น
ดาวน์โหลด artifact `lost-legacy` จาก GitHub Actions แล้วเปิดใน PCSX2

## Build
ต้องมี Linux x86-64, ps2dev v2.0.0 และไลบรารี 32 บิต ดูขั้นตอนใน `.github/workflows/build.yml`
บน Windows 11 ใช้ GitHub Actions ได้เลย (ยังไม่ได้ทดสอบ build ใน WSL2)

```
make test                 # ทดสอบระบบจำลอง ไม่ต้องมีเครื่องมือ PS2
make -C legacy            # ต้นแบบเดิม
./tools/setup-tyra.sh
export PATH="$PWD/vclpp:$PATH"
make engine && make
```

## เอกสาร
[แผน](DEVELOPMENT_PLAN.md) · [สถาปัตยกรรม](ARCHITECTURE.md) · [ออกแบบเกม](docs/DESIGN.md) · [ทดสอบ](TESTING.md) · [ประสิทธิภาพ](PERFORMANCE.md) · [TODO](TODO.md) · [ประวัติ](CHANGELOG.md)
