# SHADOW FRONT: FALLEN SIGNAL — প্রোডাকশন পরিকল্পনা ও আর্কিটেকচার

> **স্ট্যাটাস সত্যতা (জরুরি):** এই রিপোজিটরিতে ইতিমধ্যে একটি **সত্যিকারের playable browser vertical slice** আছে (`../index.html`) — ট্রেনিং + মিশন ১ "Storm Harvest"। Unreal Engine 5 প্রোডাকশন প্রজেক্টটি এই স্যান্ডবক্স পরিবেশে **বিল্ড/টেস্ট হয়নি** (এখানে UE5, GPU ও Windows বিল্ড পরিবেশ নেই)। `../UE5_Project/`-এ দেওয়া C++ স্ক্যাফোল্ড ইচ্ছাকৃতভাবে ছোট ও মডুলার রাখা হয়েছে, যাতে UE5 ইনস্টল করা মেশিনে খুলে ধাপে ধাপে গড়া যায়। কোনো কিছুকে "সম্পূর্ণ AAA তৈরি" বলে দাবি করা হচ্ছে না।

---

## ১. ভিশন

একটি গল্পনির্ভর, সিনেমাটিক, আধুনিক সামরিক FPS — যেখানে খেলোয়াড় একটি ছোট আন্তর্জাতিক
স্পেশাল টিমের নতুন সদস্য। গেমপ্লের তিন স্তম্ভ:

1. **Tactical Gunplay** — বাস্তবসম্মত রিকোয়েল, ADS, স্ট্যান্স ও দূরত্বভিত্তিক নির্ভুলতা।
2. **Stealth & Awareness** — দেখা/শোনার উপর ভিত্তি করে শত্রুর সচেতনতা বদলায়; খেলোয়াড় পথ বেছে নেয়।
3. **Story & Squad** — ব্রিফিং, রেডিও সংলাপ, সতীর্থের উপস্থিতি, নৈতিক ওজনসম্পন্ন সিদ্ধান্ত।

## ২. ধাপভিত্তিক পরিকল্পনা (আপনার নির্দেশনা অনুযায়ী)

### ধাপ ১ — Playable Vertical Slice ✅ (এই রিপোজিটরিতে সম্পন্ন)
- ট্রেনিংয়ের ছোট অংশ (লক্ষ্য, ক্রাউচ লেন, প্রোন ওয়্যার, স্প্রিন্ট)
- প্রথম বাস্তব মিশনের একটি সম্পূর্ণ খেলোয়াজগ্য অংশ: ঝড়ে জাহাজে অনুপ্রবেশ, হ্যাচ খোলা (E), প্রকৌশলী উদ্ধার, ব্রিফিং কনসোলে ডেটা ডাউনলোড, অ্যালার্মের পর ফাইট দিয়ে এক্সট্রাকশন
- Player movement (হাঁটা/স্প্রিন্ট/ক্রাউচ/প্রোন/লাফ), শুটিং (VK-7 রাইফেল + P9 পিস্তল), রিলোড, ADS
- একটি শত্রু AI (প্যাট্রল → সন্দেহ → অনুসন্ধান → কমব্যাট স্টেট মেশিন, দৃষ্টিশঙ্কু + আলো + স্ট্যান্স ভিত্তিক পারসেপশন)
- একজন সতীর্থ AI (Jonas Keller: ফলো, পথ খোঁজা, আটকে গেলে রিকভারি টেলিপোর্ট, শুধু নিশ্চিত কনট্যাক্টে সাপোর্ট ফায়ার)
- Objective system, **চেকপয়েন্ট সেভ/রিস্টোর** (এনিমি/দরজা/পিকআপ/স্কোরসহ স্ন্যাপশট), HUD (কম্পাস, অবজেক্টিভ মার্কার, হেলথ/স্ট্যামিনা, অ্যামো, স্টেলথ ইন্ডিকেটর), বেসিক মেনু + পজ + সেটিংস
- অটোমেটেড রানটাইম টেস্টে যাচাইকৃত (দেখুন `05_UE5_Setup_and_QA.md`)

### ধাপ ২ — Slice পরীক্ষা ও পলিশ (আংশিক সম্পন্ন, চলমান)
- ✅ অটোমেটেড টেস্ট: সব মিশনে এনিমি/পিকআপ/অবজেক্টিভ BFS-রিচেবিলিটি, ট্রেনিং ফ্লো, স্টেলথ পারসেপশন, ডোর ও চ্যানেল অবজেক্টিভ, চেকপয়েন্ট রিস্টোর, ডেথ→রিসপন
- ⬜ হাতে পরীক্ষা বাকি: ব্রাউজারে আসল খেলা (মাউস ফিল), মোবাইল টাচ, অডিও ব্যালান্স
- ⬜ জানা placeholder: প্রসিডিউরাল স্প্রাইট চরিত্র (মোক্যাপ/ফেসিয়াল অ্যানিমেশন নেই), সিনথেসাইজড SFX (ভয়েস অ্যাক্টিং নেই, সাবটাইটেলে সংলাপ), রে-কাস্ট রেন্ডারার (UE5-এর বদলে)

### ধাপ ৩ — পূর্ণ ক্যাম্পেইন (UE5 প্রোডাকশন)
- ১০টি মিশন (সম্পূর্ণ ডিজাইন `03_Campaign_10_Missions.md`-এ)
- কাটসিন (সিনেমাটিক ক্যামেরা + সাবটাইটেল; ফেসিয়াল অ্যানিমেশন MetaHuman/লিপ-সিঙ্ক টুল দিয়ে, সম্ভব না হলে ক্যামেরা-ভিত্তিক placeholder)
- স্কোয়াড AI সম্প্রসারণ, কভার সিস্টেম, ইন্টারঅ্যাকশন সিস্টেম, পরিবেশ বৈচিত্র্য (বৃষ্টি/কুয়াশা/ধোঁয়া)

### ধাপ ৪ — পারফরম্যান্স ও পলিশ
- প্রোফাইলিং বাজেট, গ্রাফিক্স স্কেলিং, অ্যাক্সেসিবিলিটি (সাবটাইটেল, রঙ-বন্ধু UI, রিডিউসড মোশন), ব্যালান্স পাস, বাগ ফিক্স

## ৩. আর্কিটেকচার (মডুলার)

```
SHADOW FRONT (রিপোজিটরি)
├── index.html                  ← playable browser vertical slice (এখনই খেলা যায়)
├── docs/                       ← এই ডকুমেন্টেশন সেট
└── UE5_Project/                ← UE5.5 প্রোডাকশন স্ক্যাফোল্ড (এখানে বিল্ড হয়নি)
    ├── ShadowFront.uproject
    ├── Config/                 ← DefaultEngine.ini, DefaultInput.ini
    ├── Content/
    │   ├── Blueprints/         ← BP_Player, BP_Enemy, BP_Companion, BP_HUD, BP_Door...
    │   ├── Maps/               ← L_Training, L_Ship_Corvina, ... (greybox placeholder)
    │   ├── Characters/         ← Mannequin placeholder → চূড়ান্ত মডেল
    │   ├── Weapons/            ← VK-7, P9, SMG, Sniper (mesh placeholder = greybox)
    │   ├── Animation/          ← ABP_Player1P, ABP_Enemy, Montages (Reload/Prone...)
    │   ├── UI/                 ← WBP_MainMenu, WBP_HUD, WBP_Briefing...
    │   ├── Audio/              ← SFX, radio VO, music stems
    │   └── Data/               ← Weapon DataAssets, Mission DataTables, Dialogue CSV
    └── Source/ShadowFront/
        ├── Public/Private: SFPlayerCharacter (FP movement/stance/health)
        │                   SFWeaponBase (hitscan/projectile, ammo, recoil data)
        │                   SFEnemyCharacter + SFEnemyAIController (Perception→BT)
        │                   SFCompanionCharacter (follow/recover/support fire)
        │                   SFGameMode + SFCheckpointActor (mission flow/checkpoints)
        │                   SFDialogueSubsystem (subtitle queue)
        │                   SFSaveGame (mission/checkpoint/weapon state)
        └── SFPlayerCharacter/SFWeaponBase ... (C++ কোর, Blueprint-এ সম্প্রসারণ)
```

**ডিজাইন নীতি:**
- **C++ কোর সিস্টেম, Blueprint গেমপ্লে সম্প্রসারণ** — ব্যালান্স মান DataAsset-এ, কোডে হার্ডকোড নয়।
- প্রতিটি মিশন একটি **Mission DataAsset** (location, objectives, spawns, checkpoints) দিয়ে সংজ্ঞায়িত → নতুন মিশন = নতুন ডেটা + ম্যাপ, কোড বদলায় না।
- AI: `AIPerception` (Sight/Hearing) → Blackboard (`AlertState`, `LastSeenLocation`, `TargetActor`) → Behavior Tree। C++-এ পারসেপশন/স্টেট, BT-তে আচরণ।
- সেভ: `USaveGame` স্ন্যাপশট (মিশন, চেকপয়েন্ট, অস্ত্র/অ্যামো, স্কোর) — ব্রাউজার slice-এর checkpoint snapshot-এর সরাসরি UE রূপ।

## ৪. সম্পদ কৌশল (placeholder থেকে প্রোডাকশন)

| বিষয় | Slice placeholder (এখন) | UE5 প্রোডাকশন পথ |
|---|---|---|
| চরিত্র মডেল | প্রসিডিউরাল 2D স্প্রাইট | UE Mannequin → কাস্টম রিগ (Mixamo/Accentor লাইসেন্স-চেক) → MetaHuman হেড (কাটসিনে) |
| অ্যানিমেশন | কোড-চালিত বব/ভঙ্গি | ABP + Montage (Reload, Prone, Hurt), retarget |
| পরিবেশ | টেক্সটার্ড ব্লক-আউট | Greybox → মডুলার কিট (শিপ/শহর/পাহাড়) → ডিক্যাল/ভেজিটেশন |
| অডিও | WebAudio সিন্থেসিস | রেকর্ডেড/লাইসেন্সকৃত SFX লাইব্রেরি, VO রেকর্ডিং, adaptive music stems |
| কাটসিন | সাবটাইটেল + ক্যামেরা মুভ | Sequencer সিনেমাটিক, ক্যামেরা অ্যানিমেশন, লিপ-সিঙ্ক প্লাগইন মূল্যায়ন |

## ৫. ঝুঁকি ও সীমাবদ্ধতা (সৎ তালিকা)

- **UE5 বিল্ড এই পরিবেশে যাচাই হয়নি** — স্ক্যাফোল্ড খুলতে হতে পারে, কিছু Blueprint অ্যাসেট হাতে তৈরি করতে হবে (Enhanced Input Actions, ম্যাপ, ABP)।
- AAA মানের মডেল/মোক্যাপ/VO এই স্কেলে তৈরি হয়নি; সেগুলো প্রোডাকশন ধাপের কাজ, placeholder দিয়ে কাঠামো প্রমাণ করা হয়েছে।
- ব্রাউজার slice-এর রে-কাস্ট রেন্ডারার ও UE5-এর গ্যাপ বড় — slice দিয়ে **মেকানিক্স/গল্প প্রবাহ যাচাই**, ভিজ্যুয়াল মান নয়।
