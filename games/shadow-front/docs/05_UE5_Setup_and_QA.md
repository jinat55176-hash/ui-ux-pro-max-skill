# SHADOW FRONT — UE5 সেটআপ, বিল্ড, QA ও রোডম্যাপ

> ⚠️ **সত্যতা সীমা:** নিচের UE5 স্ক্যাফোল্ড (`../UE5_Project/`) এই পরিবেশে **বিল্ড বা রান করে যাচাই করা হয়নি** — এখানে Unreal Engine, Windows বিল্ড টুলচেইন বা GPU নেই। এটি একটি ছোট, মডুলার স্টার্টার কোডবেস; প্রথমবার UE5-এ খুললে কিছু অ্যাসেট (Enhanced Input Actions, ম্যাপ, Animation Blueprint) হাতে তৈরি করতে হবে (`Content/README.md` দেখুন)। ভুয়া "সম্পূর্ণ প্রজেক্ট প্রস্তুত" দাবি করা হচ্ছে না।

---

## ১. প্রয়োজনীয়তা (Windows PC)

- Windows 10/11 64-bit, 32 GB RAM (16 ন্যূনতম), SSD, DirectX 12-সামঞ্জস্য GPU
- **Unreal Engine 5.5** (Epic Games Launcher) — স্ক্যাফোল্ড এই সংস্করণ ধরে লেখা
- Visual Studio 2022 (Desktop development with C++ workload) — UE5 প্রথম বিল্ডের জন্য
- Git (ঐচ্ছিক, ভার্সন কন্ট্রোল)

## ২. প্রজেক্ট কাঠামো

```
ShadowFront.uproject
├── Config/
│   ├── DefaultEngine.ini     ← ডিফল্ট ম্যাপ, রেন্ডারার সেটিংস
│   └── DefaultInput.ini      ← মাউস অ্যাক্সিস কনফিগ (Enhanced Input প্রধান)
├── Content/
│   ├── Maps/                 ← L_Training, L_Ship_Corvina (greybox; তৈরি করতে হবে)
│   ├── Blueprints/           ← BP_PlayerCharacter, BP_Enemy, BP_Companion, WBP_*
│   ├── Characters/           ← Mannequin placeholder প্রথমে
│   ├── Weapons/              ← greybox মেশ + DataAssets
│   ├── Animation/            ← ABP_Player1P ইত্যাদি (তৈরি করতে হবে)
│   ├── UI/                   ← UMG উইজেট (C++ বেস: SFHUDWidget)
│   └── Data/                 ← মিশন/অস্ত্র/সংলাপ ডেটা
└── Source/ShadowFront/
    ├── Public + Private
    │   ├── SFPlayerCharacter   — FP ক্যামেরা, stance (stand/crouch/prone), health, Enhanced Input
    │   ├── SFWeaponBase        — hitscan, ammo, recoil/spread ডেটা-চালিত, রিলোড টাইমার
    │   ├── SFEnemyCharacter    — health, alert state enum
    │   ├── SFEnemyAIController — AIPerception (Sight+Hearing) → Blackboard আপডেট
    │   ├── SFCompanionCharacter— follow + stuck recovery + support fire hook
    │   ├── SFGameMode          — মিশন ফ্লো, চেকপয়েন্ট delegate
    │   ├── SFCheckpointActor   — ট্রিগার বক্স → checkpoint snapshot
    │   ├── SFDialogueSubsystem — সাবটাইটেল কিউ (UI-নিরপেক্ষ)
    │   └── SFSaveGame          — মিশন/চেকপয়েন্ট/অস্ত্র/স্কোর সেভ
    └── ShadowFront.h/.cpp, Build.cs, Targets
```

## ৩. প্রথমবার খোলা ও বিল্ড (ধাপে ধাপে)

1. UE 5.5 ইনস্টল করুন; VS2022 C++ ওয়ার্কলোড নিশ্চিত করুন।
2. `UE5_Project/ShadowFront.uproject`-এ রাইট-ক্লিক → **Generate Visual Studio project files**।
3. `.sln` খুলে `Development Editor | Win64` বিল্ড করুন (প্রথম বিল্ডে কিছু সতর্কতা স্বাভাবিক)।
4. Editor-এ প্রজেক্ট খুলুন; `Content/README.md`-এর checklist অনুযায়ী:
   - Enhanced Input Actions তৈরি: `IA_Move, IA_Look, IA_Jump, IA_Sprint, IA_Crouch, IA_Prone, IA_Fire, IA_Aim, IA_Reload, IA_Interact, IA_Frag, IA_Weapon1, IA_Weapon2`
   - একটি `IMC_Default` Mapping Context-এ সেগুলো বাইন্ড করুন
   - `BP_PlayerCharacter` তৈরি করে C++ ক্লাস থেকে উত্তরাধিকার নিন, Mannequin মেশ ও অ্যাকশন অ্যাসেট বসান
   - একটি খালি ম্যাপে greybox বানিয়ে PlayerStart + GameMode ওভাররাইড সেট করুন
5. Development build চালিয়ে movement/aim/fire যাচাই করুন; তারপর মিশন ডেটা যোগ করুন।

**কমান্ড-লাইন বিল্ড (UE ইনস্টল পথ ধরে):**
```bat
:: Generate project files
"UE_5.5\Engine\Binaries\DotNET\UnrealBuildTool\UnrealBuildTool.exe" -projectfiles -project="ShadowFront.uproject" -game -engine
:: Editor target build
"UE_5.5\Engine\Build\BatchFiles\Build.bat" ShadowFrontEditor Win64 Development -Project="ShadowFront.uproject" -WaitMutex
:: Packaged game build (Shipping)
"UE_5.5\Engine\Build\BatchFiles\RunUAT.bat" BuildCookRun -project="ShadowFront.uproject" -platform=Win64 -clientconfig=Shipping -build -cook -package -stage -pak
```
(পথ আপনার ইনস্টল অনুযায়ী বদলান।)

## ৪. ব্রাউজার Vertical Slice চালানো (এখনই playable)

```bash
cd games/shadow-front
python3 -m http.server 8000 --bind 0.0.0.0
# ব্রাউজারে http://localhost:8000 — মেনু থেকে TRAINING বা STORM HARVEST
```
কোনো বিল্ড স্টেপ নেই; একক `index.html`।

## ৫. QA — যা যাচাই হয়েছে (slice, অটোমেটেড)

Node-ভিত্তিক stub-DOM harness (ক্যানভাস/অডিও প্রক্সি) দিয়ে রানটাইম টেস্ট পাস:
- ✅ দুই মিশনের গ্রিড; Training-এ সব টার্গেট/পিকআপ/এক্সট্রাক্ট BFS-পৌঁছনোযোগ্য; Ship-এ হ্যাচ বন্ধ থাকলে ক্যাবিন সিল করা, খুললে পৌঁছনো যায়, সব গার্ড বোটে পথ পায়
- ✅ Training সম্পূর্ণ ফ্লো: রিপোর্ট → টার্গেট → ক্রাউচ → প্রোন → এক্সট্রাক্ট → ডিব্রিফ
- ✅ রিলোড, পিস্তল স্যুইচ, frag বিস্ফোরণ, লাফ/ল্যান্ডিং
- ✅ চেকপয়েন্ট: মৃত্যু→রিসপনে অবস্থান/স্কোর/অবজেক্টিভ পুনরুদ্ধার
- ✅ স্টেলথ: পেছনে অদৃশ্য, মুখোমুখি দৃশ্যমান, ক্রাউচ/প্রোনে দৃশ্যমানতা কমে, সন্দেহ জমে, এনিমি বার্স্টে ড্যামেজ
- ✅ সতীর্থ Keller দূরত্ব কমিয়ে অনুসরণ করে
- ✅ Ship ফ্লো: হ্যাচ খোলা → উদ্ধার (Ghost বোনাস) → কনসোল ডাউনলোড → অ্যালার্ম রিইনফোর্সমেন্ট → এক্সট্রাক্ট → ডিব্রিফ
- ✅ পজ/রিজিউম, রেন্ডার নো-থ্রো

**হাতে পরীক্ষা বাকি (আপনার মেশিনে করুন):** আসল ব্রাউজারে মাউস-লক ফিল ও সেন্সিটিভিটি, টাচ জয়স্টিক, অডিও লেভেল ব্যালান্স, ছোট স্ক্রিনে HUD, পারফরম্যান্স (FPS) বিভিন্ন GPU-তে।

## ৬. UE5 ধাপে QA চেকলিস্ট

- [ ] AISense_Sight/Hearing টিউনিং (Sight 2048, Peripheral 75° প্রাথমিক মান; স্টেলথ ব্যালান্স)
- [ ] Behavior Tree নোড: Patrol / Investigate / Combat strafe / Search / Return
- [ ] Navigation Mesh জেনারেশন ও অফ-মেশ লাফ (যদি থাকে)
- [ ] Weapon DataAsset ব্যালান্স টেবিল (spread/recoil/reload প্রতিটি অস্ত্রে)
- [ ] CheckpointSave: প্রতিটি মিশনে মৃত্যু→রিস্টোর টেস্ট
- [ ] Settings: রেজোলিউশন, গ্রাফিক্স প্রিসেট, সেনসিটিভিটি, ভলিউম, সাবটাইটেল — সেভ ও রিলোড যাচাই
- [ ] Performance: `stat fps`, GPU প্রোফাইল; লক্ষ্য 60fps @1080p মাঝারি প্রিসেটে
- [ ] Accessibility: সাবটাইটেল আকার, রঙ-বন্ধু HUD নির্দেশক, রিডিউসড মোশন (ক্যামেরা শেক বন্ধ)

## ৭. রোডম্যাপ (ধাপ ৩–৪, UE5)

1. **Greybox вертикаl slice UE5-এ** — Training + Corvina ম্যাপ, Mannequin, ABP বেসিক, একটি এনিমি BT, Keller ফলো — ব্রাউজার slice-এর মেকানিক্স ম্যাচ করা।
2. **ক্যাম্পেইন মিশন M3–M10** — `03_Campaign_10_Missions.md` অনুযায়ী Mission DataAsset দিয়ে।
3. **কাটসিন** — Sequencer দৃশ্য প্রতি মিশনে ১টি (ব্রিফিং-শেষ/মিড/শেষ); ফেসিয়াল: MetaHuman মূল্যায়ন, না হলে ক্যামেরা+সাবটাইটেল placeholder (স্পষ্ট চিহ্নিত)।
4. **অডিও প্রোডাকশন** — বৈধ লাইসেন্সের SFX/Ambience লাইব্রেরি, VO রেকর্ডিং সেশন, adaptive music; Credits-এ attribution।
5. **পলিশ** — পারফরম্যান্স বাজেট, ব্যালান্স পাস, অ্যাক্সেসিবিলিটি, বাগ ফিক্স, প্যাকেজড বিল্ড টেস্ট।

## ৮. অ্যাসেট লাইসেন্স নীতি

- তৃতীয় পক্ষের প্রতিটি অ্যাসেটের লাইসেন্স যাচাই করে Credits-এ তালিকাভুক্ত করতে হবে।
- এই রিপোজিটরিতে বর্তমানে **কোনো তৃতীয় পক্ষের অ্যাসেট নেই** — ব্রাউজার slice-এর সব আর্ট/অডিও কোড-জেনারেটেড ও মৌলিক।
