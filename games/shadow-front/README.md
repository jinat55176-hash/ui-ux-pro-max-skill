# SHADOW FRONT: FALLEN SIGNAL — Vertical Slice

**সম্পূর্ণ মৌলিক (original) গল্প-চালিত মিলিটারি FPS** — কোনো বিদ্যমান গেমের চরিত্র, সংলাপ, ম্যাপ, লোগো বা অ্যাসেট কপি করা হয়নি।

> ⚠️ **সত্যতা:** এটি Step 1–2 অনুযায়ী **playable browser vertical slice** (training + প্রথম মিশন "Storm Harvest")। সম্পূর্ণ 10-মিশন ক্যাম্পেইন Windows/UE5-এর জন্য ডিজাইন করা হয়েছে (`docs/03`, `docs/05`) এবং `UE5_Project/`-এ একটি **unbuilt starter scaffold** দেওয়া আছে — UE5 এই পরিবেশে বিল্ড/টেস্ট হয়নি, তাই UE5 অংশকে "সম্পূর্ণ প্রস্তুত" বলে দাবি করা হচ্ছে না।

## কীভাবে খেলবেন

```bash
cd games/shadow-front
python3 -m http.server 8000 --bind 0.0.0.0
# http://localhost:8000 → TRAINING বা STORM HARVEST
```

| অ্যাকশন | কী |
|---|---|
| Move / Sprint | WASD / Shift |
| Crouch / Prone | C (Ctrl-ও) / X বা Z |
| Jump | Space |
| Aim / Fire | RMB / LMB |
| Reload / Interact | R / E |
| Frag / Weapon 1·2 | G (Q-ও) / 1, 2 |
| Pause · Mute | Esc/P · M |

মোবাইলে: বাম জয়স্টিক + ড্র্যাগ-লুক + FIRE/AIM/RELOAD/JUMP/FRAG/SPRINT/CROUCH বোতাম।

## Slice-এ যা আছে

- **Training Run** — রিপোর্ট → ৩টি পেপার টার্গেট → ক্রাউচ লেন → প্রোন তারের নিচে → স্প্রিন্ট → এক্সট্রাক্ট
- **Mission 1 — Storm Harvest** (ঝড়ের জাহাজ *MV Corvina*): সিল করা ক্যাবিন থেকে হ্যাচ খুলে ডেকে ওঠা → stealth scouting (ক্রাউচ/প্রোনে দৃশ্যমানতা কমে, সন্দেহ→কমব্যাট) → ইঞ্জিনিয়ার Petren-কে উদ্ধার (Ghost stealth বোনাস) → ব্রিজ কনসোল ডাউনলোড → অ্যালার্ম রিইনফোর্সমেন্ট → এক্সট্রাক্ট
- সতীর্থ **Jonas Keller** অনুসরণ করে, পথ খোঁজে, আটকে গেলে রিকভার করে
- অস্ত্র: ARX-7 অ্যাসল্ট রাইফেল, P-9 পিস্তল, frag গ্রেনেড — আলাদা রিকয়েল/স্প্রেড/রিলোড/সাউন্ড
- চেকপয়েন্ট রিসপন, Easy/Normal/Hard, HUD (কম্পাস/অবজেক্টিভ/অ্যামো/স্বাস্থ্য), সাবটাইটেল Radio, settings (সেনসিটিভিটি/ভলিউম/সাবটাইটেল), synthesized WebAudio (কোনো তৃতীয়-পক্ষ অডিও নেই)

## ডকুমেন্টেশন (`docs/`)

| ফাইল | বিষয় |
|---|---|
| `01_Production_Plan_and_Architecture.md` | ফেজ রোডম্যাপ, মডুলার আর্কিটেকচার, ঝুঁকি |
| `02_Story_and_Characters.md` | প্রিমিস, চরিত্র বাইবেল, 10-মিশন গল্প কাঠামো |
| `03_Campaign_10_Missions.md` | 10 মিশনের বিস্তারিত ডিজাইন (M1–M2 slice-এ playable, M3–M10 ডিজাইন মাত্র) |
| `04_Gameplay_AI_Weapons.md` | কন্ট্রোলার, অস্ত্র টেবিল, stealth, AI, HUD, সেভ |
| `05_UE5_Setup_and_QA.md` | UE5.5 সেটআপ/বিল্ড নির্দেশ, QA চেকলিস্ট, রোডম্যাপ |

## UE5 প্রজেক্ট

`UE5_Project/` — C++ কোর (Player/Enemy/Weapon/AI/Companion/GameMode/Checkpoint/Save/Dialogue) + Config। Blueprint/ম্যাপ অ্যাসেট Editor-এ হাতে তৈরি করতে হবে (`UE5_Project/Content/README.md` checklist)। **এই পরিবেশে বিল্ড হয়নি।**

## যাচাই (slice)

Node stub-DOM harness-এ অটোমেটেড রানটাইম টেস্ট পাস: দুই মিশনের BFS পৌঁছনোযোগ্যতা, সম্পূর্ণ ফ্লো (training + ship: hatch→rescue→console→reinforcements→extract→debrief), reload/weapon-switch/frag/jump, checkpoint পুনরুদ্ধার, stealth perception (rear-blind, stance scaling, suspicion→combat), companion follow। আসল ব্রাউজারে মাউস-লক ফিল/টাচ/অডিও ব্যালান্স হাতে যাচাই বাকি।
