let msg_area = document.getElementById("message");
const btn = document.getElementById("send-button");


btn.addEventListener("click" , async (event) => {
    event.preventDefault();

    const txt = msg_area.value;
    try{
        const response = await fetch('http://127.0.0.1:43432',{
            method: 'POST',
            body: txt
        })
        if(!response.ok){
            throw new Error('Server Error');
        }
         const data = await response.text();
        console.log('Success:', data);
    } catch (error) {
    console.error('Error submitting text:', error);
  }
console.log(body);
})
const form = document.getElementById("upload-form");
let immg = document.getElementById("image_upload");

form.addEventListener("submit" , async (event) => {
    event.preventDefault();
    const file = immg.files[0];
    if (!file) return;
    const fd = new FormData();
    fd.append('file', file);
    try{
        const response = await fetch('http://127.0.0.1:43432/hakimage',{
            method: 'POST',
            
            body: fd
        })
        if(!response.ok){
            throw new Error('Server Error');
        }
         const data = await response.text();
        console.log('Success:', data);
    } catch (error) {
    console.error('Error submitting text:', error);
  }
console.log(body);
})