# Horumar P2.40 — FadalOS desktop shortcut visual refresh

P2.40 wuxuu sii habeeyey muuqaalka FadalOS UEFI desktop-ka si uu ugu dhowaado desktop-yada caadiga ah ee leh shortcuts iyo taskbar. Launcher cards-ka Terminal, Files, System iyo Browser hadda waxay leeyihiin icon block, xarafka app-ka, accent color, active state iyo label/detail kala cad. Start button-ka taskbar-ka waxaa lagu daray calaamad muuqata oo FadalOS ah.

Isbeddelku wuxuu ku koobnaa presentation layer-ka. Hitboxes-ka launcher cards-ka, Start menu, taskbar restore, floating windows, Files, System, Browser iyo Terminal behavior lama beddelin. FadalOS guest-ku weli waa freestanding x86-64 UEFI path oo aan Linux, Ubuntu ama Debian runtime ahaan isticmaalin.

Verification-ka P2.40 wuxuu gudbay UEFI loader/payload build, `test-launcher-cards` iyo `test-window-controls`. Regression-ka window controls wuxuu weli ilaaliyaa pixel contracts-ka hore iyo QEMU mouse navigation-ka. UTM archive cusub looma samayn, sababtoo ah isbeddelku waa source/UI milestone oo keliya.
