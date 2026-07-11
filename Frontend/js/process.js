const createButton = document.getElementById("createProcessBtn");
const freeButton = document.getElementById("freeProcessBtn");

createButton.addEventListener("click", async () => {
    try {
        const id = Number(document.getElementById("processId").value);
        const size = Number(document.getElementById("processSize").value);
        const algorithm = document.getElementById("algorithm").value;

        const state = await createProcess(id, size, algorithm);
        renderMemoryState(state);
    }
    catch (error) {
        alert(error.message);
    }
});

freeButton.addEventListener("click", async () => {
    try {
        const id = Number(document.getElementById("freeProcessId").value);

        const state = await deleteProcess(id);
        renderMemoryState(state);
    }
    catch (error) {
        alert(error.message);
    }
});

function clearProcessUI() {
    document.getElementById("processId").value = "";
    document.getElementById("processSize").value = "";
    document.getElementById("freeProcessId").value = "";
    document.getElementById("algorithm").selectedIndex = 0;
}