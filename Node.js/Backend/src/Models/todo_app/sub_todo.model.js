import mongoose from "mongoose"

const subTodoSchema = new mongoose.Schema({
    title: {
        type: String,
        required: true,
        unique: true,
    },
    description: {
        type: String,
        required: true,
        lowercase: true,
    },
    completed: {
        type: Boolean,
        default: false,
    }
}, { timestamps: true })

export const SubTodo = mongoose.model("SubTodo", subTodoSchema)