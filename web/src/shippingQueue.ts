import $ from "jquery";
import { sendCommand } from "./websocket_api";

const shippingQueueNoRush = $("#shipping-queue-no-rush")[0] as HTMLUListElement;
const shippingQueueStandard = $("#shipping-queue-standard")[0] as HTMLUListElement;
const shippingQueueExpedited = $("#shipping-queue-expedited")[0] as HTMLUListElement;
const changePriorityButton = $("#change-priority-button")[0] as HTMLButtonElement;
const changePriorityInput = $("#change-priority-input")[0] as HTMLFormElement;
const changePriorityCancelButton = $("#change-priority-cancel")[0] as HTMLButtonElement;
const packageSelect = $("#package-select")[0] as HTMLSelectElement;
const changePrioritySubmit = $("#change-priority-submit")[0] as HTMLButtonElement;
const changShippingPriority = $("#change-shipping-priority")[0] as HTMLInputElement;

function updateShippingQueue(data: any) {
  shippingQueueNoRush.innerHTML = "";
  packageSelect.innerHTML = "";
  for (const item of data.noRush) {
    const span = document.createElement("span");
    span.innerText = item.name;
    span.className = "shipping-queue-package";
    shippingQueueNoRush.appendChild(span);
    packageSelect.appendChild(
      new Option(item.name, item.id)
    );
  }
  shippingQueueStandard.innerHTML = "";
  for (const item of data.standard) {
    const span = document.createElement("span");
    span.innerText = item.name;
    span.className = "shipping-queue-package";
    shippingQueueStandard.appendChild(span);
    packageSelect.appendChild(
      new Option(item.name, item.id)
    );
  }
  shippingQueueExpedited.innerHTML = "";
  for (const item of data.expedited) {
    const span = document.createElement("span");
    span.innerText = item.name;
    span.className = "shipping-queue-package";
    shippingQueueExpedited.appendChild(span);
    packageSelect.appendChild(
      new Option(item.name, item.id)
    );
  }
}

function changePriority() {
  changePriorityButton.onclick = () => {
    changePriorityButton.hidden = true;
    changePriorityInput.hidden = false;
  }
  changePriorityCancelButton.onclick = () => {
    changePriorityButton.hidden = false;
    changePriorityInput.hidden = true;
  }
  changePrioritySubmit.onclick = () => {
    let id = parseInt(packageSelect.value);
    let shippingPriority = parseInt(changShippingPriority.value);
    if (id !== -1 && shippingPriority != -1) {
      sendCommand("ChangePriority", {
        id: id,
        priority: shippingPriority,
      });
      changePriorityButton.hidden = false;
      changePriorityInput.hidden = true;
      changShippingPriority.value = "-1"
    }
  };
}

export { updateShippingQueue , changePriority };