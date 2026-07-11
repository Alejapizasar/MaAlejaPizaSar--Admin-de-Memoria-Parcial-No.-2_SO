
const totalMemoryInput = document.getElementById("totalMemory");
const initMemoryBtn = document.getElementById("initMemoryBtn");

const resetMemoryBtn = document.getElementById("resetMemoryBtn");



initMemoryBtn.addEventListener("click", initializeMemory);

resetMemoryBtn.addEventListener("click", resetMemorySimulation);




async function initializeMemory() {

    try {

        console.log("Elemento:", totalMemoryInput);
        console.log("Valor escrito:", totalMemoryInput.value);


        const totalMemory = Number(totalMemoryInput.value);


        console.log("Número enviado:", totalMemory);



        await initMemory(totalMemory);


        await refreshMemoryState();


    }
    catch(error){

        alert(error.message);

    }

}







async function resetMemorySimulation(){

    try{

        await resetMemory();

        clearMemoryUI();

        totalMemoryInput.value = "";

        // Llamar a process.js para limpiar sus controles
        clearProcessUI();

    }
    catch(error){

        alert(error.message);

    }

}








async function refreshMemoryState(){

    try{


        const state = await getMemoryState();


        renderMemoryState(state);


    }
    catch(error){


        console.error(error);


    }

}

