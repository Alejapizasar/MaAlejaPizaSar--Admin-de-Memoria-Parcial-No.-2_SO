const BASE_URL = "http://127.0.0.1:18080/api";

/**
 * Función genérica para realizar peticiones al backend.
 */
async function request(endpoint, method = "GET", data = null) {

    const options = {
        method,
        headers: {
            "Content-Type": "application/json"
        }
    };

    if (data !== null) {
        options.body = JSON.stringify(data);
    }

    const response = await fetch(BASE_URL + endpoint, options);

    if (!response.ok) {
        const message = await response.text();
        throw new Error(message);
    }

    return await response.json();
}

/////////////////////////////////////////////////////////
// MEMORIA DINÁMICA
/////////////////////////////////////////////////////////

async function initMemory(totalMemory) {

    return await request(
        "/memory/init",
        "POST",
        {
            totalMemory
        }
    );

}

async function createProcess(id, size, algorithm) {

    return await request(
        "/memory/process",
        "POST",
        {
            id,
            size,
            algorithm
        }
    );

}

async function deleteProcess(id) {

    return await request(
        "/memory/process/" + id,
        "DELETE"
    );

}

async function getMemoryState() {

    return await request(
        "/memory/state"
    );

}

async function resetMemory() {

    return await request(
        "/memory/reset",
        "POST"
    );

}

/////////////////////////////////////////////////////////
// PAGINACIÓN
/////////////////////////////////////////////////////////

async function initPaging(physicalMemory, virtualMemory, pageSize) {

    return await request(
        "/paging/init",
        "POST",
        {
            physicalMemory,
            virtualMemory,
            pageSize
        }
    );

}

async function loadPage(pageNumber) {

    return await request(
        "/paging/load",
        "POST",
        {
            pageNumber
        }
    );

}

async function unloadPage(pageNumber) {

    return await request(
        "/paging/unload",
        "POST",
        {
            pageNumber
        }
    );

}

async function translateAddress(virtualAddress) {

    return await request(
        "/paging/translate",
        "POST",
        {
            virtualAddress
        }
    );

}

async function getPagingState() {

    return await request(
        "/paging/state"
    );

}

async function resetPaging() {

    return await request(
        "/paging/reset",
        "POST"
    );

}