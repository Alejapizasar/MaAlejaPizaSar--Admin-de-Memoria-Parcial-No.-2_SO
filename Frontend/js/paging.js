const API_PAGING = "http://localhost:18080/api/paging";


const physicalMemoryInput =
    document.getElementById("physicalMemory");

const virtualMemoryInput =
    document.getElementById("virtualMemory");

const pageSizeInput =
    document.getElementById("pageSize");


const initPagingBtn =
    document.getElementById("initPagingBtn");


const pageNumberInput =
    document.getElementById("pageNumber");

const loadPageBtn =
    document.getElementById("loadPageBtn");



const unloadPageNumberInput =
    document.getElementById("unloadPageNumber");

const unloadPageBtn =
    document.getElementById("unloadPageBtn");



const virtualAddressInput =
    document.getElementById("virtualAddress");

const translateBtn =
    document.getElementById("translateBtn");


const translationResult =
    document.getElementById("translationResult");



const resetPagingBtn =
    document.getElementById("resetPagingBtn");





initPagingBtn.addEventListener(
    "click",
    handleInitPaging
);


loadPageBtn.addEventListener(
    "click",
    handleLoadPage
);


unloadPageBtn.addEventListener(
    "click",
    handleUnloadPage
);


translateBtn.addEventListener(
    "click",
    handleTranslateAddress
);


resetPagingBtn.addEventListener(
    "click",
    handleResetPaging
);



/*
    A partir de aquí, cada handler solo se encarga de:
    1. Leer y validar lo que el usuario escribió en el formulario.
    2. Llamar a la función correspondiente de api.js (initPaging,
       loadPage, unloadPage, translateAddress, resetPaging), que es
       quien realmente hace el fetch al backend y lanza un error si
       algo sale mal.
    3. Pintar el resultado con renderPagingState (o mostrar el error).

    Toda la lógica de fetch/JSON quedó en api.js, así que aquí no se
    repite. Esto evita tener dos lugares distintos donde arreglar un
    bug de conexión con el backend.
*/


async function handleInitPaging(){

    try{

        const physicalMemory =
            Number(physicalMemoryInput.value);

        const virtualMemory =
            Number(virtualMemoryInput.value);

        const pageSize =
            Number(pageSizeInput.value);

        if (
            physicalMemory <= 0 ||
            virtualMemory <= 0 ||
            pageSize <= 0
        ) {

            alert("Todos los valores deben ser mayores que cero.");
            return;

        }

        const state =
            await initPaging(physicalMemory, virtualMemory, pageSize);

        renderPagingState(state);

    }
    catch(error){

        alert(error.message);

    }

}


async function handleLoadPage(){

    try{

        const pageNumber =
            Number(pageNumberInput.value);

        if(pageNumber < 0 || isNaN(pageNumber)){

            alert("Ingrese un número de página válido.");
            return;

        }

        const state =
            await loadPage(pageNumber);

        renderPagingState(state);

    }
    catch(error){

        alert(error.message);

    }

}


async function handleUnloadPage(){

    try{

        const pageNumber =
            Number(unloadPageNumberInput.value);

        if(pageNumber < 0 || isNaN(pageNumber)){

            alert("Ingrese un número de página válido.");
            return;

        }

        const state =
            await unloadPage(pageNumber);

        renderPagingState(state);

    }
    catch(error){

        alert(error.message);

    }

}


async function handleTranslateAddress(){

    try{

        const virtualAddress =
            Number(virtualAddressInput.value);

        if(virtualAddress < 0 || isNaN(virtualAddress)){

            alert("Ingrese una dirección válida.");
            return;

        }

        const result =
            await translateAddress(virtualAddress);

        if(result.success){

            translationResult.innerHTML = `

                <p>Página: ${result.pageNumber}</p>

                <p>Offset: ${result.offset}</p>

                <p>Marco: ${result.frameNumber}</p>

                <p>Dirección física: ${result.physicalAddress}</p>

            `;

        }
        else{

            translationResult.innerHTML = `

                <p>La página no está cargada</p>

            `;

        }

    }
    catch(error){

        console.error(error);

    }

}


async function handleResetPaging(){

    try{

        const state =
            await resetPaging();

        renderPagingState(state);

        clearPagingUI();

        // Limpiar formulario
        physicalMemoryInput.value = "";
        virtualMemoryInput.value = "";
        pageSizeInput.value = "";

        pageNumberInput.value = "";
        unloadPageNumberInput.value = "";
        virtualAddressInput.value = "";

        translationResult.innerHTML = "";

    }
    catch(error){

        alert(error.message);

    }

}


function clearPagingUI(){

    document.getElementById("pagingSummary").innerHTML = `
        <p>Memoria física: --</p>
        <p>Memoria virtual: --</p>
        <p>Tamaño página: --</p>
        <p>Marcos: --</p>
        <p>Páginas: --</p>
    `;

    document.getElementById("pagingMap").innerHTML = "";

    document.querySelector("#framesTable tbody").innerHTML = "";

    document.querySelector("#pageTable tbody").innerHTML = "";

    translationResult.innerHTML = "";

}


function renderPagingState(state){

    const pagingMap =
    document.getElementById("pagingMap");


pagingMap.innerHTML = "";


state.frames.forEach(frame => {


    const block =
        document.createElement("div");


    block.style.height = "45px";
    block.style.margin = "5px 0";
    block.style.border = "1px solid black";
    block.style.display = "flex";
    block.style.alignItems = "center";
    block.style.justifyContent = "center";


    if(frame.occupied){

        block.style.backgroundColor =
            "#FFA94D";


        block.textContent =
            `Marco ${frame.frameNumber} | Página ${frame.virtualPageNumber}`;

    }
    else{

        block.style.backgroundColor =
            "#7CFC7C";


        block.textContent =
            `Marco ${frame.frameNumber} | Libre`;

    }


    pagingMap.appendChild(block);


});

    document
    .getElementById("pagingSummary")
    .innerHTML = `

        <p>
        Memoria física:
        ${state.physicalMemory} KB
        </p>

        <p>
        Memoria virtual:
        ${state.virtualMemory} KB
        </p>

        <p>
        Tamaño página:
        ${state.pageSize} KB
        </p>

        <p>
        Marcos:
        ${state.totalFrames}
        </p>

        <p>
        Páginas:
        ${state.totalPages}
        </p>

    `;




    const framesBody =
        document.querySelector(
            "#framesTable tbody"
        );


    framesBody.innerHTML = "";



    state.frames.forEach(frame => {


        framesBody.innerHTML += `

            <tr>

                <td>
                ${frame.frameNumber}
                </td>


                <td>
                ${frame.occupied ? "SI" : "NO"}
                </td>


                <td>
                ${frame.virtualPageNumber}
                </td>


            </tr>

        `;


    });






    const pageBody =
        document.querySelector(
            "#pageTable tbody"
        );


    pageBody.innerHTML = "";



    state.pageTable.forEach(page => {


        pageBody.innerHTML += `

            <tr>

                <td>
                ${page.pageNumber}
                </td>


                <td>
                ${page.present ? "SI" : "NO"}
                </td>


                <td>
                ${page.frameNumber}
                </td>


            </tr>

        `;


    });


}