const memoryTab =
    document.getElementById("memoryTab");


const pagingTab =
    document.getElementById("pagingTab");


const memoryView =
    document.getElementById("memoryView");


const pagingView =
    document.getElementById("pagingView");




memoryTab.addEventListener(
    "click",
    () => {

        memoryView.style.display = "flex";
        pagingView.style.display = "none";


        memoryTab.classList.add("active");
        pagingTab.classList.remove("active");

    }
);





pagingTab.addEventListener(
    "click",
    () => {

        memoryView.style.display = "none";
        pagingView.style.display = "flex";


        pagingTab.classList.add("active");
        memoryTab.classList.remove("active");

    }
);