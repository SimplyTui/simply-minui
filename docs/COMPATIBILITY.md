# Compatibility

| Item | Supported configuration or verification status |
| --- | --- |
| Hardware | Anbernic RG SP, dual-card configuration |
| TF1 | Official BaseOS 1.7.2 image for RG SP, obtained separately |
| TF2 | Complete Simply MinUI runtime. Clean spare-card installation passed |
| Upgrade | Upgrade migration and rollback deferred. Clean spare-card installation passed |
| Existing saves and states | Preserve relative ROM paths and existing data. Verify representative saves and states on the spare card. Compatibility across unrelated core builds is unverified |
| Other hardware and OS versions | Outside this release's supported configuration |
| HDMI and RTC-capable games | Deferred |
| Comparative performance and timed endurance | Deferred. Physical functional testing and qualitative gameplay observations are recorded separately |

The optional TF1 bitmap uses the BaseOS boot-resource partition. Normal installation requires no TF1 changes if BaseOS is already installed. The TF2 frontend has no separate startup splash. [BaseOS 1.7.2](https://github.com/pvaibhav/BaseOS/releases/tag/v1.7.2)
