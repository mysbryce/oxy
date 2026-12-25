# Showcase

Apps made with Oxy, with all of their code. Read them, run them, or start your own app from one.

## Appchat

A chat with everybody on the same server. The window is native, the messages travel over a WebSocket, and the server keeps them in SQLite.

![The chat, with messages by three people. Your own are blue and on the right](pictures/appchat.png)

All of it is Blood: the app, the server, and the messages between them. The code is at [mysbryce/oxy-example-appchat](https://github.com/mysbryce/oxy-example-appchat).

### Try it

You need [Oxy](install.md) on Windows. Start the server:

```sh
git clone https://github.com/mysbryce/oxy-example-appchat
cd oxy-example-appchat
blood run server.main
```

Then open the app in a second terminal, and once more in a third one to talk to yourself:

```sh
cd oxy-example-appchat/app
oxy dev
```

### What you can learn from it

| In the app | How it works |
|---|---|
| The window never waits for the network | The connection runs in [a thread of its own](messages.md#work-that-takes-long), and `oxy.send` brings the news |
| Enter sends a message | The field and the button are in a [form](components/form.md) |
| The list stays at the newest message | It is a [log](components/log.md) |
| Your name is there again the next time | [Settings](desktop.md) keep it |
| A test joins and talks like a person | [`oxy.native.check`](testing.md) uses the real window, with a real server |

The server is a small program without a window. One loop looks after everybody, and three SQL statements keep the messages.

> [!WARNING]
> This is an example for a network that you trust. The chat has no passwords and no encryption of its own.

## Your app

Did you make something with Oxy? [Open an issue](https://github.com/mysbryce/oxy/issues/new/choose) with a link and a picture, and it can be here too.
