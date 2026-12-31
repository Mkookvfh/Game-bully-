# สถาปัตยกรรม

```
main.cpp
  └─ Game (game.cpp)        จอย, กล้อง, วาดฉาก
       ├─ School (sim.cpp)  เวลา, ตาราง, ความเห็น, ข่าวลือ (C++ ล้วน)
       ├─ Model             กล่องสีต่อ vertex
       └─ Hud (hud.cpp)     ตัวหนังสือ 3x5 วาดเป็นสามเหลี่ยม
              └─ Tyra StaticPipeline (VU1)
```

กฎ: `sim.cpp` ห้าม include Tyra หรือ PS2SDK เพื่อให้ `make test` รันบน PC ได้

## ยังไม่มี
collision, pathfinding, sector/streaming, LOD, เสียง, เซฟ, อากาศ

## dependency (ล็อกเวอร์ชัน)
- PS2DEV v2.0.0
- Tyra `b4be27a` และ vclpp `95911cd` (`tools/setup-tyra.sh`)
- `-include functional` และ `tools/bin2s` ทำให้ Tyra build กับ SDK นี้ได้
