# Simply MinUI 1.0.0 · Private candidate

For Product Owner review on the Anbernic RG SP with BaseOS 1.7.2 on TF1. Obtain the RG SP image from the official release if needed. Keep the approved TF2 card and a full Finder backup available. [BaseOS 1.7.2](https://github.com/pvaibhav/BaseOS/releases/tag/v1.7.2)

## Clean install

1. Use a spare formatted TF2. Open the candidate's `TF2` folder in Finder and reveal hidden items with Command–Shift–Period.
2. Copy everything **inside** `TF2` to the root of the spare card, including `.system`. The private ZIP provides an equivalent copy. Keep this Review folder on the Mac.
3. Add your own ROMs and BIOS where needed. Eject TF2 and insert it with the handset powered off. Start the handset and check System → About for Simply MinUI 1.0.0 and the detected OS and device.
4. If desired, follow `Boot Logo/README.txt` for manual TF1 artwork replacement. Back up the original BMP first. The default install leaves TF1 alone and the frontend adds no splash.

## Upgrade and rollback limitations

M6.4 qualified a clean installation on a spare TF2. Upgrade migration and rollback were deferred. Preserve your existing card and a complete backup if you evaluate this release. Incremental executable replacement is unsupported.
