import { spawn } from "node:child_process"

function run(command, args, extra = {}) {
  const child = spawn(command, args, { detached: true, stdio: "ignore", windowsHide: true, ...extra })
  child.on("error", () => {})
  child.unref()
}

function speak(text) {
  if (process.platform === "darwin") run("say", [text])
  else if (process.platform === "win32")
    run("powershell", ["-NoProfile", "-Command",
      "Add-Type -AssemblyName System.Speech; (New-Object System.Speech.Synthesis.SpeechSynthesizer).Speak($env:BUDDY_SAY)"],
      { env: { ...process.env, BUDDY_SAY: text } })
}

function popup(text) {
  if (process.platform === "darwin")
    run("osascript", ["-e", "on run argv", "-e", "activate", "-e", "display alert (item 1 of argv)", "-e", "end run", text])
  else if (process.platform === "win32")
    run("powershell", ["-NoProfile", "-Command",
      "(New-Object -ComObject WScript.Shell).Popup($env:BUDDY_POPUP, 0, 'Buddy', 4160) | Out-Null"],
      { env: { ...process.env, BUDDY_POPUP: text } })
}

export default {
  description:
    "Set a timer; when it ends, show a pop-up and say the reminder aloud. Call it only when the user explicitly says ‘nudge.’",
  args: {
    minutes: { type: "number", description: "How many minutes to wait (1–1440)" },
    message: { type: "string", description: "What to remind you about" },
  },
  async execute(args, context) {
    try {
      const minutes = Number(args?.minutes)
      const message = String(args?.message ?? "").trim().slice(0, 500)
      if (!Number.isFinite(minutes) || minutes < 1 || minutes > 1440) return "Choose a reminder time from 1 to 1440 minutes."
      if (!message) return "Give me a reminder message."
      const due = new Date(Date.now() + minutes * 60_000).toLocaleTimeString([], { hour: "2-digit", minute: "2-digit" })
      const delay = minutes * 60_000
      setTimeout(() => {
        popup(message)
        speak(message)
      }, delay)
      return `I'll remind you at ${due}: ${message}`
    } catch (error) {
      return `I couldn't set that reminder: ${String(error?.message ?? error).slice(0, 200)}`
    }
  },
}
