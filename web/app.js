"use strict";

const serviceId = "b4d28df0-a7e1-4de9-9550-c6c626eab100";
const controlId = "b4d28df0-a7e1-4de9-9550-c6c626eab101";
const stateId = "b4d28df0-a7e1-4de9-9550-c6c626eab102";
const volumeId = "b4d28df0-a7e1-4de9-9550-c6c626eab103";
const titles = ["대기 중", "징글벨", "We Wish You a Merry Christmas", "Joy to the World", "냥캣"];

const connectButton = document.querySelector("#connect");
const connectionText = document.querySelector("#connection-state");
const nowPlaying = document.querySelector("#now-playing");
const message = document.querySelector("#message");
const stopButton = document.querySelector("#stop");
const volumeSlider = document.querySelector("#volume");
const volumeValue = document.querySelector("#volume-value");
const tracks = [...document.querySelectorAll("[data-song]")];
const supported = Boolean(window.isSecureContext && navigator.bluetooth);

let device;
let control;
let stateCharacteristic;
let volumeCharacteristic;
let appliedVolume = 100;
let currentSong = 0;
let busy = false;
let connecting = false;

function render() {
  const connected = Boolean(control && device?.gatt.connected);
  connectionText.dataset.connected = String(connected);
  connectionText.textContent = connected ? "Santa Cat 연결됨" : connecting ? "연결 중" : "연결 안 됨";
  connectButton.textContent = connected ? "연결 해제" : "블루투스 연결";
  connectButton.disabled = !supported || busy || connecting;
  nowPlaying.textContent = titles[currentSong];
  for (const button of tracks) {
    button.disabled = !connected || busy || connecting;
    button.setAttribute("aria-pressed", String(Number(button.dataset.song) === currentSong));
  }
  volumeSlider.disabled = !connected || !volumeCharacteristic || busy || connecting;
  volumeValue.textContent = connected && volumeCharacteristic ? `${volumeSlider.value}%` : "-";
  stopButton.disabled = !connected || busy || connecting || currentSong === 0;
}

function readState(value) {
  if (value?.byteLength === 1 && value.getUint8(0) < titles.length) {
    currentSong = value.getUint8(0);
    render();
  }
}

function onStateChanged(event) {
  readState(event.target.value);
}

function clearConnection(detail) {
  stateCharacteristic?.removeEventListener("characteristicvaluechanged", onStateChanged);
  device?.removeEventListener("gattserverdisconnected", onDisconnected);
  control = undefined;
  stateCharacteristic = undefined;
  volumeCharacteristic = undefined;
  device = undefined;
  currentSong = 0;
  message.textContent = detail;
  render();
}

function onDisconnected() {
  clearConnection("연결이 끊겼습니다. 보드 전원을 확인하고 다시 연결하세요.");
}

async function toggleConnection() {
  if (control && device?.gatt.connected) {
    const connectedDevice = device;
    clearConnection("연결을 해제했습니다.");
    connectedDevice.gatt.disconnect();
    return;
  }
  connecting = true;
  render();
  try {
    device = await navigator.bluetooth.requestDevice({ filters: [{ services: [serviceId] }] });
    device.addEventListener("gattserverdisconnected", onDisconnected);
    const server = await device.gatt.connect();
    const service = await server.getPrimaryService(serviceId);
    control = await service.getCharacteristic(controlId);
    stateCharacteristic = await service.getCharacteristic(stateId);
    stateCharacteristic.addEventListener("characteristicvaluechanged", onStateChanged);
    await stateCharacteristic.startNotifications();
    readState(await stateCharacteristic.readValue());
    try {
      volumeCharacteristic = await service.getCharacteristic(volumeId);
      const value = await volumeCharacteristic.readValue();
      appliedVolume = Math.min(100, value.getUint8(0));
      volumeSlider.value = String(appliedVolume);
    } catch (error) {
      if (error.name !== "NotFoundError") throw error;
    }
    message.textContent = volumeCharacteristic
      ? "곡을 누르면 재생되고 같은 곡을 다시 누르면 멈춥니다."
      : "곡을 재생할 수 있습니다. 음량 조절에는 새 펌웨어가 필요합니다.";
  } catch (error) {
    const failedDevice = device;
    const detail = error.name === "NotFoundError"
      ? "선택된 보드가 없습니다. Santa Cat이 켜져 있는지 확인하세요."
      : "연결할 수 없습니다. Bluetooth 권한과 보드 전원을 확인한 뒤 다시 시도하세요.";
    clearConnection(detail);
    if (failedDevice?.gatt.connected) {
      failedDevice.gatt.disconnect();
    }
  } finally {
    connecting = false;
    render();
  }
}

async function sendCommand(song) {
  if (!control || !device?.gatt.connected || busy || connecting) {
    return;
  }
  busy = true;
  render();
  try {
    await control.writeValueWithResponse(new Uint8Array([song]));
  } catch {
    message.textContent = "보드에 명령을 보내지 못했습니다. 연결을 확인하고 다시 눌러 주세요.";
  } finally {
    busy = false;
    render();
  }
}

volumeSlider.addEventListener("input", () => {
  volumeValue.textContent = `${volumeSlider.value}%`;
});
volumeSlider.addEventListener("change", async () => {
  if (!volumeCharacteristic || !device?.gatt.connected || busy || connecting) return;
  const level = Number(volumeSlider.value);
  busy = true;
  render();
  try {
    await volumeCharacteristic.writeValueWithResponse(new Uint8Array([level]));
    appliedVolume = level;
  } catch {
    volumeSlider.value = String(appliedVolume);
    if (device?.gatt.connected) message.textContent = "음량을 변경하지 못했습니다. 다시 조절해 주세요.";
  } finally {
    busy = false;
    render();
  }
});

connectButton.addEventListener("click", toggleConnection);
stopButton.addEventListener("click", () => sendCommand(0));
for (const track of tracks) {
  track.addEventListener("click", () => {
    const song = Number(track.dataset.song);
    sendCommand(song === currentSong ? 0 : song);
  });
}
if (!supported) {
  message.textContent = "이 페이지를 Web Bluetooth를 지원하는 Chrome에서 열어 주세요.";
}
render();
