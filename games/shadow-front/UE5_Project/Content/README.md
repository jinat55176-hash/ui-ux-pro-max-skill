# Content/ — হাতে তৈরি করতে হবে (UE5-এ খোলার পর)

এই ফোল্ডারে এখন কোনো .uasset নেই — প্রথমবার Editor-এ খুলে নিচের checklist অনুযায়ী তৈরি করুন (binary অ্যাসেট টেক্সট হিসেবে এখানে কমিট করা অসম্ভব/অনুচিত):

## Maps (greybox)
- [ ] `L_Training` — 30×20m রেঞ্জ: লেন ডিভাইডার, ক্রাউচ দেয়াল, প্রোন তার, PlayerStart + Checkpoint
- [ ] `L_Ship_Corvina` — স্টর্ম জাহাজ ডেক: সিল করা ক্যাবিন (ডোর Actor), ব্রিজ কনসোল, এক্সট্রাক্ট ট্রিগার, Keller Follow পয়েন্ট, Petren NPC
- [ ] প্রতিটি ম্যাপে: NavMeshBoundsVolume, PlayerStart, ASFCheckpointActor, WorldSettings GameMode override = SFGameMode

## Input (Enhanced Input)
- [ ] `IA_Move` (Vector2D), `IA_Look` (Vector2D), `IA_Jump` (Digital), `IA_Crouch`, `IA_Prone`, `IA_Sprint`, `IA_Aim`, `IA_Fire`, `IA_Reload`, `IA_Interact`, `IA_Frag`, `IA_Weapon1`, `IA_Weapon2`
- [ ] `IMC_Default`: WASD→Move, Mouse XY→Look, Space→Jump, LeftShift→Sprint, Ctrl/C→Crouch, X/Z→Prone, RMB→Aim, LMB→Fire, R→Reload, E→Interact, G/Q→Frag, 1/2→Weapons
- [ ] `BP_PlayerCharacter` (parent ASFPlayerCharacter): DefaultMappingContext + IA_* অ্যাসাইন, Mannequin মেশ (প্রথমে capsule-এও চলবে), weapon socket

## AI
- [ ] `BP_Enemy` (parent ASFEnemyCharacter) + AIController = ASFEnemyAIController
- [ ] BehaviorTree `BT_Enemy`: Selector[ Combat (MoveTo Target/strafe, Fire), Suspicious (MoveTo LastKnown, LookAround), Patrol (Patrol points) ] — Keys: TargetActor, LastKnownLocation, bTargetVisible (C++-এ সেট হয়)
- [ ] `BP_Companion` (parent ASFCompanionCharacter) + BT Follow (MoveTo FollowTarget, stop at 220cm), stuck recovery C++-এ আছে

## Weapons (DataAssets / BP children of ASFWeaponBase)
- [ ] `BP_ARX7`, `BP_PDW9`, `BP_LR12`, `BP_P9` — WeaponData মান `docs/04_Gameplay_AI_Weapons.md` টেবিল থেকে; greybox মেশ + Fire/Reload Sound (লাইসেন্সকৃত লাইব্রেরি থেকে)
- [ ] Muzzle flash, tracer, impact VFX (Niagara) — placeholder cube পর্যন্ত গ্রহণযোগ্য, Credits-এ উল্লেখ করুন

## UI (UMG, C++ বেস পরে যোগ করা যাবে)
- [ ] `WBP_MainMenu`, `WBP_HUD` (crosshair, ammo, health, objective, compass), `WBP_Pause`, `WBP_Briefing`, `WBP_Debrief`, `WBP_Settings`, `WBP_Letterbox` (cutscene bars + subtitles DialogueSubsystem OnLine বাইন্ড)
- [ ] Settings সেভ: USFSaveGame বা GameUserSettings

## Animation
- [ ] `ABP_Player1P`: Idle/Walk/Run/Crouch/Prone/Aim/Reload blend; প্রথমে Mannequin locomotion, পরে কাস্টম রিগ
- [ ] ফেসিয়াল/lip-sync: MetaHuman মূল্যায়ন; সম্ভব না হলে ক্যামেরা+সাবটাইটেল placeholder (স্পষ্টভাবে চিহ্নিত)

> সত্যতা: উপরের কোনোটিই এই রিপোতে আছে বলে দাবি করা হচ্ছে না। ব্রাউজার slice (`../index.html`) এখনই playable প্রোটোটাইপ।
