# MODERN WARFARE: Zero Hour — Fan-Made Browser Tribute

An original first-person shooter campaign in a single `index.html`, inspired by
**Call of Duty 4: Modern Warfare (2007)**. All story, characters, art and code are
original — no assets, text or characters from the original game are used, and this
project is not affiliated with Activision.

## The story

General Anton Volkov has seized the republic of Vardania behind a false-flag bombing
and is moving a stolen tactical warhead to launch from hidden sites. As **Sgt. Daniel
Reyes** (Force Recon), attached to Captain Harrington's SAS liaison team with Lt. Cole
on intelligence, you fight through five linked missions:

| # | Mission | Objective style |
|---|---|---|
| 1 | **First Light** — Port Kestrel | Infiltrate, plant a tracker, clear patrols, extract |
| 2 | **Village of Ashes** — Bratsk | Clear the village, rescue Dr. Lena Voss, escort her out |
| 3 | **Iron Road** — Eastern Checkpoint | Hold the checkpoint against waves, then board the convoy |
| 4 | **Silent Silo** — Mount Orlov | Plant charges on 3 launch points under a night infiltration |
| 5 | **Zero Hour** — Novograd Bunker | Defeat Col. Sokolov, secure the launch console, extract |

Each mission has a written briefing, radio chatter with subtitles, timed story beats,
and a debrief. Progress, weapons and best score save to `localStorage`.

## Realistic player mechanics

- Pointer-lock mouse aim (with drag-look fallback) + pitch
- **ADS** (hold RMB) — tighter spread, red-dot sight, slower movement
- Recoil kick with recovery, weapon bob/sway, sprint weapon raise, reload animation
- Sprint with stamina, crouch, jump; head-bob and footstep audio
- Regenerating health with directional damage vignette
- 4 weapons: **M4A1** (start), **MP5**, **M590 shotgun**, **SR-25 sniper** (picked up in missions)
- Frag grenades (`G`) with arcing physics and AoE; explosive red barrels chain-detonate
- Hitmarkers, headshot bonus, tracers, muzzle flash, kill feed, campaign score
- Enemy AI: patrols, sight/LOS checks, BFS pathfinding around buildings, strafing,
  burst fire, marksmen telegraphing shots, a boss who calls reinforcements

## Controls

| Action | Desktop | Touch |
|---|---|---|
| Move / look | WASD + mouse (click to capture) | Left joystick + drag right side |
| Fire / aim | LMB / hold RMB | FIRE / AIM buttons |
| Sprint / crouch / jump | Shift / C / Space | SPRINT / CROUCH / JUMP buttons |
| Reload / frag | R / G | RELOAD / FRAG buttons |
| Weapons | 1–4, wheel | auto-equip on pickup, 1–4 n/a |
| Pause | P / Esc | Pause button |

## Run

Open `index.html` in a browser, or serve the folder:

```bash
python3 -m http.server 8000 --bind 0.0.0.0
```

## Tech

Custom raycast engine (textured walls, z-buffered billboard sprites, procedural
soldier/weapon art) · synthesized WebAudio gunfire/radio/explosions · difficulty
select (Recruit → Veteran) · graphics quality + sensitivity settings · no dependencies.
