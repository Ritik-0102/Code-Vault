import express from 'express'
import cors from 'cors'
import cookieParser from 'cookie-parser'

const app = express()

app.use(cors({
    origin: process.env.CORS_ORIGIN, // Replace with your frontend URL
    credentials: true, // Allow cookies to be sent
}))


app.use(express.json({limit: '16kb'})) // Limit the size of incoming JSON payloads to 16kb
app.use(express.urlencoded({ extended: true })) // Parse URL-encoded bodies (as sent by HTML forms)
app.use(express.static('public')) // Serve static files from the 'public' directory
app.use(cookieParser())

export {app}