# Simply MinUI 1.0.0

Simply MinUI adapts Shaun Inman's MinUI for the Anbernic RG SP with BaseOS 1.7.2. It is an independent, free, non-commercial community project.

- Collections shows the full library and keeps up to 12 unique, launchable games in Recently Played.
- Focus Mode switches to a curated game list without clearing saved selections.
- Dark and Light appearances use the same controls, layout and typography.
- System includes Date & Time and About. The existing MinUI launch, save and resume workflows are preserved.
- The optional 720 × 480 boot logo can replace the BaseOS logo on TF1. TF2 starts directly into the Launcher or resumes the saved game.

## Clean installation

Clean installation and the optional TF1 boot logo passed physical acceptance on Anbernic RG SP with BaseOS 1.7.2 and a spare TF2. Obtain the official BaseOS 1.7.2 image for RG SP separately. Copy the complete TF2 package, including the hidden `.system` folder, onto a spare card. The optional logo is installed manually using the instructions in the package.

Upgrade migration and rollback were deferred and remain unverified for this release. Individual executable replacement is unsupported. The package excludes ROMs, BIOS, saves, private user data and the BaseOS image.

## Compatibility and verification

Game launch and resume passed in the same handset session. No defects were reported. The game and core were not recorded, so the result does not establish compatibility for any particular core or title. Other hardware and OS versions remain unverified. HDMI, RTC-capable games, comparative performance measurements and timed endurance remain deferred. Technical acceptance is complete. Public distribution remains pending clearance and approval.

## Provenance

The private candidate uses feature-locked source commit `e41e001bb5b3239253dbc0ee857c9f83df0ccb90` with approved Simply MinUI 1.0.0 build metadata. The upstream MinUI baseline is `dbf89435a5179788418ff3573042cf9c7e75d9e0`. The proposed release tag is `v1.0.0`. Credit goes to Shaun Inman, the original MinUI contributors and the wider MinUI community. [Project repository](https://github.com/SimplyTui/simply-minui) · [Original MinUI](https://github.com/shauninman/MinUI) · [BaseOS 1.7.2](https://github.com/pvaibhav/BaseOS/releases/tag/v1.7.2)
