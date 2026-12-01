# Dynabook AccuPoint helper for macOS

This experimental macOS app translates HID report 24 from the Synaptics I²C device (USB vendor and product identifiers `06cb:cddc`) into pointer movement and left and right clicks. It targets the blue AccuPoint stick and the two physical buttons above the trackpad. Keep the existing VoodooI2CHID trackpad configuration active.

On the Portégé X30L-J PCR10E-208, the HID capture showed both physical buttons and motion from the stick. A prototype confirmed pointer movement and clicks through the macOS session event tap. The standalone app was built and signed locally. The standalone app works on the tested Dynabook once the required permissions are granted.

## Build and run

With Apple's command-line developer tools installed, run this from the repository root:

```bash
bash tools/accupoint/build.sh "$HOME/Applications/Dynabook AccuPoint.app"
open "$HOME/Applications/Dynabook AccuPoint.app"
```

Create `~/Applications` first if it does not exist. Under **System Settings → Privacy & Security**, enable **Dynabook AccuPoint** in **Input Monitoring** and **Accessibility**, then open it again. The app runs in the background without a window. Verify the buttons, stick, and trackpad. To start the helper automatically, add **Dynabook AccuPoint.app** manually under **System Settings → General → Login Items & Extensions → Open at Login**.

To stop the helper, quit **DynabookAccuPoint** in Activity Monitor. To remove it, delete the app and revoke its permissions. It makes no EFI changes and does not record HID reports.
