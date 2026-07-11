const summary = document.getElementById("memorySummary");
const memoryMap = document.getElementById("memoryMap");
const blocksTableBody = document.querySelector("#blocksTable tbody");

function renderMemoryState(state) {

    renderSummary(state);

    renderMemoryMap(state.blocks);

    renderBlocksTable(state.blocks);

}

function clearMemoryUI(){

    document.getElementById("memorySummary").innerHTML = `
        <p>Total: --</p>
        <p>Usada: --</p>
        <p>Libre: --</p>
        <p>Fragmentación: --</p>
    `;

    document.getElementById("memoryMap").innerHTML = "";

    document.querySelector("#blocksTable tbody").innerHTML = "";

}

function renderSummary(state) {

    summary.innerHTML = `
        <p><strong>Total:</strong> ${state.totalMemory} KB</p>
        <p><strong>Usada:</strong> ${state.usedMemory} KB</p>
        <p><strong>Libre:</strong> ${state.freeMemory} KB</p>
        <p><strong>Fragmentación:</strong> ${state.externalFragmentation} KB</p>
    `;

}

function renderMemoryMap(blocks) {

    memoryMap.innerHTML = "";

    let total = 0;

    blocks.forEach(block => total += block.size);

    blocks.forEach(block => {

        const div = document.createElement("div");

        const porcentaje = total === 0 ? 100 : (block.size / total) * 100;

        div.style.width = porcentaje + "%";

        div.style.height = "60px";

        div.style.display = "flex";

        div.style.alignItems = "center";

        div.style.justifyContent = "center";

        div.style.border = "1px solid black";

        div.style.boxSizing = "border-box";

        div.style.fontWeight = "bold";

        div.style.backgroundColor =
            block.state === "LIBRE"
                ? "#7CFC90"
                : "#FFB347";

        div.textContent =
            block.state === "LIBRE"
                ? `Libre (${block.size})`
                : `P${block.processId} (${block.size})`;

        memoryMap.appendChild(div);

    });

}

function renderBlocksTable(blocks) {

    blocksTableBody.innerHTML = "";

    blocks.forEach(block => {

        const row = document.createElement("tr");

        row.innerHTML = `
            <td>${block.start}</td>
            <td>${block.size}</td>
            <td>${block.state}</td>
            <td>${block.processId}</td>
        `;

        blocksTableBody.appendChild(row);

    });

}