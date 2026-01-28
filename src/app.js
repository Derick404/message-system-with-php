const ws = new WebSocket('ws://localhost:8081');
const messages = document.getElementById('messages');
const nameInput = document.getElementById('name');
const messageInput = document.getElementById('message');
const fileInput = document.getElementById('file');
const sendBtn = document.getElementById('send');

ws.onmessage = (event) => {
    const data = JSON.parse(event.data);
    messages.innerHTML += `<p><strong>${data.name}:</strong> ${data.content}</p>`;
};

sendBtn.onclick = () => {
    if (!nameInput.value) {
        ws.send(JSON.stringify({type: 'register', name: nameInput.value}));
    }
    const content = messageInput.value;
    if (content) {
        ws.send(JSON.stringify({type: 'message', content}));
        messageInput.value = '';
    }
    if (fileInput.files[0]) {
        // Upload file via fetch to /api/upload, then send message with file path
        const formData = new FormData();
        formData.append('file', fileInput.files[0]);
        fetch('/api/upload', {method: 'POST', body: formData})
            .then(res => res.json())
            .then(data => {
                ws.send(JSON.stringify({type: 'message', content: `[File: ${data.path}]`}));
            });
        fileInput.value = '';
    }
};